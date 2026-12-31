"""Dropped status records and direct branches keep every guest-visible result."""
import os
from pathlib import Path
import random
import subprocess

import pytest
from test_translation_function import translator
from test_translation_product import _compile
import translation_function
import translation_lifting
import translation_status_liveness as liveness

ROOT = Path(__file__).resolve().parents[2]
GROUP = ('#ifdef RECOMP_STATUS_FLAGS_SUPPORTED', '#endif')


def program(rng, length):
    """Random register code with forward branches; ESP and memory stay fixed."""
    reg = lambda: rng.choice((0, 1, 2, 3, 6, 7))
    low = lambda: rng.randrange(4)
    def one():
        kind = rng.randrange(20)
        pair = lambda a, b: 0xc0 | a << 3 | b
        if kind < 7:
            op = rng.choice((0x01, 0x29, 0x21, 0x09, 0x31, 0x39, 0x39, 0x39, 0x85, 0x85, 0x11, 0x19))
            width = rng.randrange(3)
            if width == 2: return bytes((op-1, pair(low(), low())))
            return b'\x66'*width + bytes((op, pair(reg(), reg())))
        if kind == 7: return bytes((rng.choice((0x40, 0x48))+reg(),))
        if kind == 8: return bytes((0xf7, rng.choice((0xd8, 0xd0))+reg()))
        if kind == 9: return bytes((0xc1, rng.choice((0xe0, 0xe8, 0xf8, 0xc0, 0xd0))+reg(), rng.choice((0, 1, 5, 31))))
        if kind == 10: return bytes((0xd3, rng.choice((0xe0, 0xe8, 0xf8))+reg()))
        if kind == 11: return bytes((0x89, pair(reg(), reg())))
        if kind == 12: return bytes((0x0f, 0x90+rng.randrange(16), 0xc0+low()))
        if kind == 13: return bytes((0x0f, 0x40+rng.randrange(16), pair(reg(), reg())))
        if kind == 14: return bytes((rng.choice((0xf5, 0xf8, 0xf9, 0x9e, 0x9f)),))
        if kind == 15: return bytes((0x0f, rng.choice((0x2e, 0x2f)), pair(rng.randrange(2), rng.randrange(2))))
        if kind == 16: return bytes((0xf7, 0xe0+reg()))
        if kind == 17: return bytes((0x0f, 0xa3, pair(reg(), reg())))
        return None
    parts = [one() for _ in range(length)]
    parts.append(b'\xc3')
    for index in range(length-1, -1, -1):
        if parts[index] is None:
            reach = rng.randrange(index+1, min(length, index+6)+1)
            skip = sum(map(len, parts[index+1:reach]))
            parts[index] = bytes((0x70+rng.randrange(16), skip))
    return b''.join(parts)


def translate(raw, name, optimised, monkeypatch):
    with monkeypatch.context() as patch:
        if not optimised:
            patch.setattr(translation_function, 'remove_dead_records', lambda lines: lines)
            patch.setattr(translation_lifting, '_EXACT', frozenset())
            consumer = translation_lifting._consumer
            patch.setattr(translation_lifting, '_consumer', lambda c, i, s, exact=False: consumer(c, i, s))
        t, info = translator(raw.hex())
        return t.translate_function(0x1000, info).replace('guest_body', name)


LOOPS = ['b90a00000001d849790275fac3', '31c083c00339d87cf90f92c1c3', '29d8740383c10139c87f0229c8c3']
HARNESS = r'''
typedef void (*body)(void);
struct state {uint32_t r[7];tsfp_status_flags f;RecompXmm x[2];};
static uint64_t seed=88172645463325252ull;
static uint32_t word(void){seed^=seed<<13;seed^=seed>>7;seed^=seed<<17;
 static const uint32_t edge[]={0,1,2,0x7f,0x80,0xff,0x7fff,0x8000,0xffff,0x7fffffff,0x80000000u,0xffffffffu};
 return seed&256?edge[(seed>>32)%12]:(uint32_t)(seed>>24);}
static struct state run(body f,const struct state *in){struct state out;
 g_eax=in->r[0];g_ecx=in->r[1];g_edx=in->r[2];g_ebx=in->r[3];g_esi=in->r[4];g_edi=in->r[5];g_esp=in->r[6];
 g_status_flags=in->f;g_xmm0=in->x[0];g_xmm1=in->x[1];f();memset(&out,0,sizeof out);
 out.r[0]=g_eax;out.r[1]=g_ecx;out.r[2]=g_edx;out.r[3]=g_ebx;out.r[4]=g_esi;out.r[5]=g_edi;out.r[6]=g_esp;
 out.f=g_status_flags;out.x[0]=g_xmm0;out.x[1]=g_xmm1;return out;}
int main(void){static const float values[]={0.f,-0.f,1.f,-1.f,INFINITY,NAN};g_xbox_mem_offset=(ptrdiff_t)ram;
 for(unsigned p=0;p<sizeof plain/sizeof plain[0];p++)for(unsigned t=0;t<TRIALS;t++){struct state in,a,b;memset(&in,0,sizeof in);
  for(int i=0;i<6;i++)in.r[i]=word();in.r[6]=4096;if(p>=PROGRAMS){in.r[3]&=255;in.r[3]|=1;}
  in.f.value=(word()&0x8d5)|2;in.f.known=(t&1?0x8d5:word()&0x8d5)|2;
  for(int i=0;i<2;i++)in.x[i].f[0]=values[word()%6];
  a=run(plain[p],&in);b=run(optimised[p],&in);
  if(memcmp(&a,&b,sizeof a)){fprintf(stderr,"program %u trial %u flags %x/%x %x/%x\n",p,t,a.f.value,a.f.known,b.f.value,b.f.known);return 1;}}
 puts("equal");return 0;}
'''


@pytest.mark.parametrize('variant', ['production', 'blind_calls', 'short_kill'])
def test_random_programs_keep_registers_and_status(tmp_path, monkeypatch, variant):
    if variant == 'blind_calls':
        monkeypatch.setattr(liveness, '_REQUIRED', (0,)*16)
    if variant == 'short_kill':
        original = liveness._record
        def broken(match):
            node = original(match)
            if node and match[2] == 'shift': node.kills = liveness.ALL
            return node
        monkeypatch.setattr(liveness, '_record', broken)
    rng = random.Random(20261231)
    programs = [program(rng, rng.randrange(6, 34)) for _ in range(160)]
    raws = programs + [bytes.fromhex(raw) for raw in LOOPS]
    code = []
    for index, raw in enumerate(raws):
        code += [translate(raw, f'plain_{index}', False, monkeypatch), translate(raw, f'optimised_{index}', True, monkeypatch)]
    text = '\n'.join(code)
    before = sum(t.count('tsfp_status_alu(')+t.count('tsfp_status_logic(') for t in code[::2])
    kept = sum(t.count('tsfp_status_alu(')+t.count('tsfp_status_logic(') for t in code[1::2])
    assert kept < before*.6, (kept, before)
    for name in ('recomp_types.h', 'guest_status_flags.h', 'guest_state.c'):
        (tmp_path/name).write_bytes((ROOT/'src/runtime'/name).read_bytes())
    tables = ''.join(f'static void (*const {kind}[])(void)={{{",".join(f"{kind}_{i}" for i in range(len(raws)))}}};\n'
                     for kind in ('plain', 'optimised'))
    source = tmp_path/'liveness.c'
    source.write_text('#define RECOMP_FAST_ENTRY(site) 0\n#define RECOMP_GENERATED_CODE 1\n#include "recomp_types.h"\n'
                      '#include <stdio.h>\n#include <stdlib.h>\n#include <math.h>\nptrdiff_t g_xbox_mem_offset;\n'
                      f'static uint64_t storage[1024];\n#define ram storage\n#define TRIALS 600\n#define PROGRAMS {len(programs)}\n'
                      + text + tables + HARNESS, encoding='utf-8')
    flag = '/DTSFP_RECORD_STATUS_FLAGS=1' if os.name == 'nt' else '-DTSFP_RECORD_STATUS_FLAGS=1'
    exe = _compile(tmp_path, source, extra=[tmp_path/'guest_state.c', flag])
    result = subprocess.run([str(exe)], capture_output=True, text=True, timeout=60)
    if variant == 'production':
        assert result.returncode == 0, result.stdout+result.stderr
        assert 'equal' in result.stdout
    else:
        assert result.returncode == 1 and 'program' in result.stderr, 'Mutation escaped'


def record(name, *arguments): return [GROUP[0], f'tsfp_status_{name}(&g_status_flags,{",".join(arguments)});', GROUP[1]]


FULL = record('alu', '32', 'a', 'b', '0', 'r', '1', 'TSFP_STATUS_FLAGS')
KEEP_CARRY = record('alu', '32', 'a', '1', '0', 'r', '0', 'TSFP_STATUS_FLAGS & ~TSFP_FLAG_CF')


@pytest.mark.parametrize('lines,records', [
    ([*FULL, 'eax = 1;', *FULL, 'esp += 4; return;'], 1),
    ([*FULL, 'sub_00001000();', *FULL, 'return;'], 2),
    ([*FULL, 'unknown_helper(eax);', *FULL, 'return;'], 2),
    ([*FULL, 'RECOMP_AFTER_STORE32(0x1, esp);', *FULL, 'return;'], 1),
    ([*FULL, *KEEP_CARRY, 'return;'], 2),
    ([*KEEP_CARRY, *FULL, 'return;'], 1),
    ([*FULL, 'if (eax) goto loc_00000002;', *FULL, 'return;', 'loc_00000002: ;', 'return;'], 2),
    ([*FULL, 'if (eax) goto loc_00000002;', *FULL, 'return;', 'loc_00000002: ;', *FULL, 'return;'], 2),
    ([*FULL, 'goto loc_00000009;'], 1),
    (['#ifdef OTHER', *FULL, 'goto loc_00000002;', '#endif', 'return;', 'loc_00000002: ;', *FULL, 'return;'], 2),
    ([*FULL, *record('forget', 'TSFP_STATUS_FLAGS'), 'return;'], 2),
])
def test_paths_and_barriers(lines, records):
    result = liveness.remove_dead_records(lines)
    assert sum('tsfp_status_' in line for line in result) == records
    assert sum(line.startswith('#if') for line in result) == sum(line == '#endif' for line in result)
