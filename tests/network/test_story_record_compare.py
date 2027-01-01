import importlib.util
import math
from pathlib import Path

PATH = Path(__file__).resolve().parents[2] / 'tools/network/story_record_compare.py'
SPEC = importlib.util.spec_from_file_location('story_record_compare', PATH)
tool = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(tool)


def log(path, role, shift, change=None, rows=480):
    lines = ['unrelated output']
    for i in range(rows):
        t = i * .25
        row = dict(scene=5, state=7, flags='80008', section='46465031', cp=1, epoch=1, weapon=25, x=8 * math.sin(t / 7) + t / 5)
        if change:
            change(t, row)
        lines.append(f"[PC-STORY-REC] v=1 ms={1_800_000_000_000 + int(t * 1000) - shift} role={role} tick={i * 15} "
                     f"epoch={row['epoch']} scene={row['scene']} state={row['state']} flags={row['flags']} "
                     f"section={row['section']} zones=2 cp={row['cp']} "
                     f"p0={row['x']:.2f},0.00,{t / 3:.2f},90.0,0.0,15.0,{row['weapon']},2 "
                     f"p1={row['x'] + 2:.2f},0.00,{t / 3:.2f},90.0,0.0,15.0,25,2")
    lines.append('[PC-STORY-REC] v=1 ms=18000')  # cut by a crash
    path.write_text('\n'.join(lines), encoding='utf-8')
    return tool.read(path)


def test_equal_sessions_agree_despite_different_clocks(tmp_path):
    shift, findings = tool.compare(log(tmp_path / 'h', 1, 0), log(tmp_path / 'g', 2, 3200))
    assert abs(shift - 3200) <= 250 and findings == []


def test_missed_reload_is_reported_with_its_time(tmp_path):
    def stale(t, row):
        if t >= 60:
            row.update(x=row['x'] + 50)

    def reload(t, row):
        if t >= 60:
            row.update(cp=3, epoch=2, section='46465032')

    shift, findings = tool.compare(log(tmp_path / 'h', 1, 0, reload), log(tmp_path / 'g', 2, -1000, stale))
    kinds = {kind for _, _, kind, _, _ in findings}
    assert {'cp', 'epoch', 'section', 'position p0', 'position p1'} <= kinds
    assert all(abs(start - 1_800_000_060_000) <= 500 for start, *_ in findings)


def test_short_network_delay_is_not_a_finding(tmp_path):
    def late(t, row):
        if 30 <= t < 31:
            row.update(cp=3, weapon=8)

    assert tool.compare(log(tmp_path / 'h', 1, 0, late), log(tmp_path / 'g', 2, 0))[1] == []


def test_empty_log_has_no_result(tmp_path):
    assert tool.compare([], log(tmp_path / 'g', 2, 0)) == (0, [])
