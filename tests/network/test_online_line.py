"""The test-only slow line delays and loses packets, and is off by default."""
import pathlib, sys
import pytest
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[2]/'tools'/'network'))
from online_transport import Bridge, TestLine


def bridge(clock):
    return Bridge('aa'*32, 'bb'*16, bind=('127.0.0.1', 0), clock=lambda: clock[0])


def test_line_is_off_without_the_variable(monkeypatch):
    monkeypatch.delenv('TSFP_TEST_NETWORK_LINE', raising=False)
    room = bridge([10.0])
    try:
        assert room.line is None
    finally:
        room.close()


@pytest.mark.parametrize('text', ['', 'x', '100', '-1,0,0', '100,10,101', '5001,0,0', 'nan,0,0'])
def test_line_rejects_bad_settings(text):
    assert TestLine.parse(text) is None


def test_line_delays_in_order_and_loses_packets():
    line = TestLine.parse('100,30,0')
    for i in range(200):
        line.put(i*.001, i)
    assert line.take(.099) == []
    out = []
    for step in range(100, 400):
        now = step*.001
        for i in line.take(now):
            assert now >= i*.001+.0999
            out.append(i)
    assert out == list(range(200))  # the relay rejects overtaken packets
    lossy = TestLine.parse('0,0,20')
    for i in range(5000):
        lossy.put(0, i)
    assert 3800 < len(lossy.take(1)) < 4200


def test_bridge_holds_received_packets(monkeypatch):
    monkeypatch.setenv('TSFP_TEST_NETWORK_LINE', '100,0,0')
    clock, seen = [10.0], []
    room = bridge(clock)
    try:
        room.from_network = lambda packet, endpoint: seen.append(packet)
        sender = bridge(clock)
        sender.wan.sendto(b'first', room.wan.getsockname())
        for _ in range(20):
            room.poll(.01)
        assert seen == []
        clock[0] += .11
        room.poll(0)
        assert seen == [b'first']
        sender.close()
    finally:
        room.close()
