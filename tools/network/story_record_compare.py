"""Lay a host and a guest play recording over each other and list where they part.

Usage: story_record_compare.py HOST_LOG GUEST_LOG [--distance METRES] [--seconds S]

Both logs hold [PC-STORY-REC] lines written by the co-op build. The clocks of two
computers differ, so the offset is estimated from the players' own movement.
"""
import argparse
import bisect
import math
import re
import statistics

LINE = re.compile(r'\[PC-STORY-REC\] v=1 (.*)')


def read(path):
    rows = []
    with open(path, encoding='utf-8', errors='replace') as log:
        for text in log:
            match = LINE.search(text)
            if not match:
                continue
            try:
                row = dict(part.split('=', 1) for part in match[1].split())
                row['ms'] = int(row['ms'])
                int(row['flags'], 16)
                if not {'scene', 'state', 'section', 'cp', 'epoch'} <= row.keys():
                    continue
                row['players'] = {
                    int(key[1:]): [float(value) for value in row[key].split(',')]
                    for key in list(row) if re.fullmatch(r'p\d', key)}
                if any(len(values) != 8 for values in row['players'].values()):
                    continue
            except (KeyError, ValueError):
                continue  # A crash can cut the last line short.
            rows.append(row)
    return rows


def nearest(rows, clock, ms):
    i = bisect.bisect_left(clock, ms)
    return min((rows[k] for k in (i - 1, i) if 0 <= k < len(rows)),
               key=lambda row: abs(row['ms'] - ms), default=None)


def gap(a, b):
    """Largest distance between both views of one player, or None."""
    shared = a['players'].keys() & b['players'].keys()
    return max((math.dist(a['players'][s][:3], b['players'][s][:3]) for s in shared), default=None)


def offset(host, guest, limit=15000):
    """Milliseconds to add to guest clocks. Coarse search, then refined."""
    clock = [row['ms'] for row in guest]
    moving = [b for a, b in zip(host, host[1:])
              if a['scene'] == b['scene'] and (gap(a, b) or 0) > .3]
    sample = moving[::max(1, len(moving) // 400)]
    if not sample:
        return 0

    def cost(shift):
        found = []
        for row in sample:
            other = nearest(guest, clock, row['ms'] - shift)
            if other and abs(other['ms'] + shift - row['ms']) < 400 and other['scene'] == row['scene']:
                value = gap(row, other)
                if value is not None:
                    found.append(min(value, 20.))
        return statistics.fmean(found) if len(found) * 2 >= len(sample) else 99.

    best = min(range(-limit, limit + 1, 500), key=lambda s: (cost(s), abs(s)))
    return min(range(best - 500, best + 501, 50), key=lambda s: (cost(s), abs(s - best)))


def compare(host, guest, distance=6., seconds=3.):
    """Return (offset, findings): differences that last longer than `seconds`."""
    if not host or not guest:
        return 0, []
    shift, clock = offset(host, guest), [row['ms'] for row in guest]
    open_, findings = {}, []

    def close(kind, end):
        start, detail = open_.pop(kind)
        if end - start['ms'] >= seconds * 1000:
            findings.append((start['ms'], (end - start['ms']) / 1000, kind, start['scene'], detail))

    for row in host:
        other = nearest(guest, clock, row['ms'] - shift)
        now = {}
        if not other or abs(other['ms'] + shift - row['ms']) > 2000:
            now['guest silent'] = ''
        elif other['scene'] != row['scene']:
            now['scene'] = f"host {row['scene']} guest {other['scene']}"
        else:
            for key in ('state', 'section', 'cp', 'epoch'):
                if row.get(key) != other.get(key):
                    now[key] = f'host {row.get(key)} guest {other.get(key)}'
            if (int(row['flags'], 16) ^ int(other['flags'], 16)) & 0x200:
                now['cutscene'] = f"host {row['flags']} guest {other['flags']}"
            for slot in row['players'].keys() & other['players'].keys():
                a, b = row['players'][slot], other['players'][slot]
                if math.dist(a[:3], b[:3]) > distance:
                    now[f'position p{slot}'] = f'host {a[:3]} guest {b[:3]}'
                if int(a[6]) != int(b[6]):
                    now[f'weapon p{slot}'] = f'host {int(a[6])} guest {int(b[6])}'
        for kind in [k for k in open_ if k not in now]:
            close(kind, row['ms'])
        for kind, detail in now.items():
            open_.setdefault(kind, (row, detail))
    for kind in list(open_):
        close(kind, host[-1]['ms'])
    return shift, sorted(findings)


def main():
    import time
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('host')
    parser.add_argument('guest')
    parser.add_argument('--distance', type=float, default=6.)
    parser.add_argument('--seconds', type=float, default=3.)
    args = parser.parse_args()
    host, guest = read(args.host), read(args.guest)
    shift, findings = compare(host, guest, args.distance, args.seconds)
    print(f'host {len(host)} rows, guest {len(guest)} rows, clock offset {shift} ms, {len(findings)} differences')
    for start, length, kind, scene, detail in findings:
        print(time.strftime('%H:%M:%S', time.localtime(start / 1000)), f'{length:6.1f}s', f'scene {scene}', kind, detail)


if __name__ == '__main__':
    main()
