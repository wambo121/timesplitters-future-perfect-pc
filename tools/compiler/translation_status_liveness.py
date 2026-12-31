"""Remove arithmetic-status records that no path can observe.

Every ALU instruction publishes six status bits, but the next one usually
replaces them unread. This backward analysis runs over the final statements of
one function. Anything it does not recognise, every call and every return is
assumed to read all bits, so callers, callees and saved contexts still receive
exactly the flags the original records produce.
"""
import re

ALL = 0x8d5
_NAMES = {'TSFP_FLAG_CF': 1, 'TSFP_FLAG_PF': 4, 'TSFP_FLAG_AF': 16, 'TSFP_FLAG_ZF': 64,
          'TSFP_FLAG_SF': 128, 'TSFP_FLAG_OF': 2048, 'TSFP_STATUS_FLAGS': ALL}
_REQUIRED = (2048, 2048, 1, 1, 64, 64, 65, 65, 128, 128, 4, 4, 2176, 2176, 2240, 2240)
# Expressions and guest-memory/register primitives that cannot reach the status
# cell. Names missing here are treated as readers.
_NEUTRAL = frozenset('''if while for switch sizeof MEM8 MEM16 MEM32 MEM64 MEMF MEMD SMEM8 SMEM16 SMEM32
    PUSH32 POP32 LO8 HI8 LO16 SET_LO8 SET_HI8 SET_LO16 XBOX_PTR UINT64_C INT64_C UINT32_C
    fp_top fp_pop fp_push fp_st fp_st1 isnan isfinite isinf signbit trunc nearbyint sqrt sqrtf fabs
    atan2 sin cos tan fmod modf ldexp frexp log2 exp2 copysign remquo memcpy memset
    RECOMP_AFTER_STORE32 RECOMP_PUSH_IMM_U32_AT RECOMP_LOAD_GLOBAL_U32 RECOMP_STORE_GLOBAL_U32
    RECOMP_LOAD_U8_AT RECOMP_F32_ADD_AT RECOMP_F32_SUB_AT RECOMP_F32_MUL_AT RECOMP_F32_DIV_AT
    RECOMP_I32_TO_F32_AT RECOMP_I32_TO_F64 RECOMP_FLOAT_BRANCH_AT RECOMP_DF_STEP
    RECOMP_XMM_SET32 RECOMP_XMM_SET64 RECOMP_XMM_SET128 int8_t int16_t int32_t uint8_t uint16_t
    uint32_t int64_t uint64_t int float double defined'''.split())
_GUARD = '#ifdef RECOMP_STATUS_FLAGS_SUPPORTED'
_COMMENT = re.compile(r'/\*.*?\*/')
_RECORD = re.compile(r'(if \(_alu_carry_known\) |else )?tsfp_status_(alu|logic|write|shift|rotate|forget)\(&g_status_flags,(.*)\);$')
_CONDITION = re.compile(r'tsfp_status_condition\(&g_status_flags,(\d+),')
_CARRY_KNOWN = 'unsigned _alu_carry_known = (g_status_flags.known & TSFP_FLAG_CF) != 0;'
_CALLED = re.compile(r'\b([A-Za-z_]\w*)\s*\(')
_LABEL = re.compile(r'(loc_[0-9A-Fa-f]+):')
_GOTO = re.compile(r'\bgoto (\w+);')


def _arguments(text):
    result, depth, start = [], 0, 0
    for index, letter in enumerate(text):
        depth += (letter in '([') - (letter in ')]')
        if letter == ',' and not depth:
            result.append(text[start:index]); start = index+1
    return [*result, text[start:]]


def _mask(text):
    """Evaluate a constant status mask, or None when it is not one."""
    words = re.findall(r'\w+', text)
    if re.search(r'[^\w\s&|~()]', text) or any(w not in _NAMES and not w.isdigit() for w in words):
        return None
    return eval(re.sub(r'[A-Z]\w+', lambda m: str(_NAMES[m[0]]), text), {'__builtins__': {}}) & ALL


def _reads(text):
    """Status bits an ordinary statement may observe."""
    needed = 0
    for code in _CONDITION.findall(text):
        if int(code) >= len(_REQUIRED): return ALL
        needed |= _REQUIRED[int(code)]
    text = _CONDITION.sub('(', text)
    if 'RECOMP_STATUS_CARRY(' in text:
        needed |= 1
        text = text.replace('RECOMP_STATUS_CARRY(', '(')
    if ('g_status_flags' in text or re.search(r'\breturn\b|\basm\b|__', text)
            or any(name not in _NEUTRAL for name in _CALLED.findall(text))):
        return ALL
    return needed


class _Node:
    __slots__ = ('needs', 'kills', 'writes', 'falls', 'targets')

    def __init__(self, needs=0, kills=0, writes=0, falls=True, targets=()):
        self.needs, self.kills, self.writes, self.falls, self.targets = needs, kills, writes, falls, targets


def _record(match):
    """Describe one status record; None keeps the conservative default."""
    conditional, kind, text = match.groups()
    arguments = _arguments(text)
    needs = kills = 0
    if kind == 'alu':
        writes = _mask(arguments[-1])
        kills = writes
    elif kind == 'logic':
        writes = kills = ALL
    elif kind == 'write':
        if len(arguments) != 3: return None
        defined, undefined = _mask(arguments[0]), _mask(arguments[2])
        if defined is None or undefined is None: return None
        writes = kills = defined | undefined
    elif kind == 'forget':
        # Only knowledge is dropped; the stored value stays visible to PUSHFD.
        writes = _mask(arguments[-1])
    else:
        # A zero count changes nothing, so earlier bits remain visible.
        writes, needs = ALL, int(kind == 'rotate')
    if writes is None: return None
    for argument in arguments: needs |= _reads(argument)
    return _Node(needs, 0 if conditional else kills, writes)


def _parse(lines):
    nodes, labels, stack = [], {}, []
    for index, raw in enumerate(lines):
        text = _COMMENT.sub(' ', raw).strip()
        if text.startswith('#'):
            if text.startswith('#if'): stack.append([text == _GUARD, True])
            elif text.startswith('#else') and stack: stack[-1][1] = not stack[-1][0]
            elif text.startswith('#endif') and stack: stack.pop()
            nodes.append(_Node()); continue
        if any(not active for _, active in stack):
            nodes.append(_Node()); continue
        if match := _LABEL.match(text): labels[match[1]] = index
        node = None
        if match := _RECORD.match(text): node = _record(match)
        elif text == _CARRY_KNOWN: node = _Node(needs=1)
        if node is None:
            targets = tuple(_GOTO.findall(text))
            # Alternatives under any other feature macro may both be absent.
            certain = all(guard for guard, _ in stack)
            falls = not (certain and re.fullmatch(r'goto \w+;', text))
            node = _Node(_reads(text), 0, 0, falls, targets)
        nodes.append(node)
    return nodes, labels


def remove_dead_records(lines):
    """Return the function's lines without unobservable status records."""
    lines = [part for line in lines for part in line.split('\n')]
    if not any('tsfp_status_' in line for line in lines): return lines
    nodes, labels = _parse(lines)
    count = len(nodes)
    before = [0]*(count+1)
    before[count] = ALL
    after = [0]*count
    changed = True
    while changed:
        changed = False
        for index in range(count-1, -1, -1):
            node = nodes[index]
            live = before[index+1] if node.falls else 0
            for target in node.targets:
                live |= before[labels[target]] if target in labels else ALL
            after[index] = live
            # An unobserved record is dropped, so it needs nothing itself.
            entry = live if node.writes and not node.writes & live else node.needs | (live & ~node.kills)
            if entry != before[index]:
                before[index] = entry
                changed = True
    dead = {index for index, node in enumerate(nodes) if node.writes and not node.writes & after[index]}
    # An if/else pair can only disappear as a whole.
    for index, line in enumerate(lines):
        if line.strip().startswith('if (_alu_carry_known) tsfp_status_'):
            if not {index, index+1} <= dead: dead -= {index, index+1}
    kept = [line for index, line in enumerate(lines) if index not in dead]
    result = []
    for line in kept:
        if line.strip() == '#endif' and result and result[-1].strip() == _GUARD: result.pop()
        else: result.append(line)
    return result
