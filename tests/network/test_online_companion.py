"""Player-side process lifetime without a server installation."""
import os
from pathlib import Path
import subprocess
import sys
import time

ROOT = Path(__file__).resolve().parents[2]


def test_game_process_detects_parent_exit(tmp_path):
    """An abrupt parent exit must stop supervision without trusting a recycled PID."""
    monitor = (
        'import sys,time; from pathlib import Path; from online_platform import GameProcess; '
        'parent=GameProcess(int(sys.argv[1])); folder=Path(sys.argv[2]); '
        'folder.joinpath("ready").touch(); deadline=time.monotonic()+15\n'
        'while not parent.exited() and time.monotonic()<deadline: time.sleep(.02)\n'
        'folder.joinpath("result").write_text(str(parent.exited())); parent.close()\n')
    owner = ('import subprocess,sys,os,time; '
             'subprocess.Popen([sys.executable,"-c",sys.argv[1],str(os.getpid()),sys.argv[2]]); '
             'time.sleep(20)')
    env = dict(os.environ, PYTHONPATH=str(ROOT/'tools/network'))
    process = subprocess.Popen([sys.executable, '-c', owner, monitor, str(tmp_path)], env=env)
    try:
        deadline = time.monotonic()+10
        while not (tmp_path/'ready').exists() and time.monotonic()<deadline:
            time.sleep(.02)
        assert (tmp_path/'ready').exists()
        process.terminate(); process.wait(timeout=5)
        while not (tmp_path/'result').exists() and time.monotonic()<deadline:
            time.sleep(.02)
        assert (tmp_path/'result').read_text() == 'True'
    finally:
        if process.poll() is None:
            process.terminate(); process.wait(timeout=5)


def test_only_a_signalled_handle_ends_supervision(monkeypatch):
    """A failed wait is not proof that the game ended."""
    monkeypatch.syspath_prepend(str(ROOT/'tools/network'))
    import online_platform
    monkeypatch.setattr(online_platform.sys, 'platform', 'win32')
    parent = online_platform.GameProcess.__new__(online_platform.GameProcess)
    parent.handle = 1
    for code, ended in ((0x102, False), (0xffffffff, False), (0, True)):
        parent.kernel = type('Kernel', (), dict(WaitForSingleObject=staticmethod(lambda *_: code)))
        assert parent.exited() is ended


def test_bridge_survives_socket_errors_and_short_relay_silence(monkeypatch):
    monkeypatch.syspath_prepend(str(ROOT/'tools/network'))
    import online_client
    from online_transport import Bridge
    bridge = Bridge('11'*32, '22'*16)
    calls = []
    def poll():
        calls.append(1)
        if len(calls) < 3:
            raise OSError('network is unreachable')
        bridge.stopped.set()
    monkeypatch.setattr(bridge, 'poll', poll)
    bridge.run()
    assert len(calls) == 3 and bridge.dropped == 2
    bridge.close()
    # The game waits 30 s for a silent player; ours must not give up earlier.
    assert 30 < online_client.RELAY_SILENCE < 90


def test_helper_records_why_it_stopped(tmp_path, monkeypatch):
    monkeypatch.syspath_prepend(str(ROOT/'tools/network'))
    import online_menu
    from types import SimpleNamespace
    monkeypatch.setattr(online_menu, 'ROOT', tmp_path)
    log = tmp_path/'Logs/online-events.log'
    def run(parent, stop=False):
        result = tmp_path/'1.ready'
        if stop:
            result.with_suffix('.stop').touch()
        online_menu.run(SimpleNamespace(result=result, compatibility='11'*32), parent)
        return log.read_text().splitlines()[-1]
    alive = SimpleNamespace(exited=lambda: False, close=lambda: None)
    assert run(SimpleNamespace(exited=lambda: True, close=lambda: None)).endswith('helper stopped: game process ended')
    assert run(alive, stop=True).endswith('helper stopped: game asked to stop')
    now = [100.0]
    bridge = SimpleNamespace(relay=('x', 1), relay_seen=88.0, clock=lambda: now[0])
    worst, event = online_menu.relay_gap_event(bridge, 0)
    assert worst == 12 and event is None
    bridge.relay_seen = 100.0
    assert online_menu.relay_gap_event(bridge, worst) == (0, 'relay answered again after 12 s')
    for number in range(250):
        online_menu.log_event(str(number))
    assert len(log.read_text().splitlines()) == 200
