"""Compile the shared problem-report core and check its files, limits and keys."""
import os
import subprocess
from pathlib import Path

import pytest
from native_compiler import native_compiler

ROOT = Path(__file__).resolve().parents[2]
CASES = ('inactive', 'limits', 'history', 'duplicate', 'flood', 'category', 'write_failure', 'shutdown',
         'session_end', 'idle', 'one_frame', 'scale', 'unavailable', 'f8', 'digits', 'held_digit', 'typing',
         'partner', 'saved_text', 'menu_button', 'exit')


@pytest.fixture(scope='module')
def report_exe(tmp_path_factory):
    folder = tmp_path_factory.mktemp('report')
    compiler, env = native_compiler(folder)
    source = ROOT / 'tests/diagnostics/pc_report.c'
    exe = folder / ('pc-report.exe' if os.name == 'nt' else 'pc-report')
    if os.name == 'nt':
        args = [compiler, '/nologo', '/std:c11', '/O2', '/W4', '/WX', str(source), '/Fe:' + str(exe)]
    else:
        args = [compiler, '-std=c11', '-O2', '-Wall', '-Wextra', '-Werror', str(source), '-lm', '-lpthread', '-o', str(exe)]
    result = subprocess.run(args, cwd=folder, env=env, capture_output=True, text=True, timeout=60)
    assert result.returncode == 0, result.stdout + result.stderr
    return exe


@pytest.mark.parametrize('case', CASES)
def test_pc_report(report_exe, tmp_path, case):
    result = subprocess.run([str(report_exe), case], cwd=tmp_path, capture_output=True, text=True, timeout=30)
    assert result.returncode == 0, result.stdout + result.stderr
    if case == 'exit':
        folder, = (tmp_path / 'reports').iterdir()
        text = (folder / 'report.txt').read_text()
        assert 'values\n' in text and 'image=2x2\n' in text and 'category=3\n' in text
        assert (folder / 'screen.bmp').stat().st_size == 54 + 2 * 8
