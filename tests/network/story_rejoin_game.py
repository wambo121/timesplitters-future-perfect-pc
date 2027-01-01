"""A guest vanishes and a player joins the running Story match shortly after.

Only the test's own guest game is ended; the replacement waits in the native
lobby browser and joins with ordinary menu input. No game memory is written.
"""
import json
import re
import subprocess
import time

from story_death_retry_game import state_line


def rejoin(runs,append,children,launch,code,evidence,delay=8,reload_between=True):
    record=dict(delay=delay,reload_between=reload_between,samples=[])
    old,new='guest','rejoined'
    runs[new]=runs[old].with_name(runs[old].name.removesuffix(old)+new)

    def current(role):
        try:return json.loads((runs[role]/'current.json').read_text())
        except (OSError,ValueError):return {}

    def trace(role):
        try:return (runs[role]/'run0.err').read_text(errors='replace')
        except OSError:return ''

    def observe(seconds,done=None,description=''):
        limit=time.monotonic()+seconds;shown=None
        while time.monotonic()<limit:
            view={}
            for role in ('host',new):
                state=current(role)
                if state:view[role]=[state.get(k) for k in ('game_state','scene','network_phase','player_slots','context_states')]
            view['departures']=trace('host').count('[PC-STORY-DEPARTURE]')
            if view!=shown:
                row=dict(at=round(time.monotonic()-started,1),step=description,**view)
                record['samples'].append(row);print('Rejoin',json.dumps(row),flush=True);shown=view
            for role in ('host',new):
                assert role not in children or children[role].poll() is None,(role+' game ended during '+description,trace(role)[-1200:])
            if done and done():return True
            time.sleep(.2)
        assert not done,'Timed out: '+description+' '+json.dumps(shown)

    def reload_host(description):
        before=trace('host').count('[PC-STORY-RESTART]')
        append('host',label='rejoin-reload',keys=[112,13],gap=.15,wait=1)
        observe(60,lambda:trace('host').count('[PC-STORY-RESTART]')>before,description)

    started=time.monotonic()
    # Files of an earlier run must not count as the joining player's state.
    for name in ('current.json','run0.err','report.json'):(runs[new]/name).unlink(missing_ok=True)
    append('host',label='rejoin-god',keys=[112,36,112],gap=.3,wait=1)
    pid=int(re.findall(r'^Child \d+ (\d+)',(evidence/'guest-runner.log').read_text(errors='replace'),re.M)[-1])
    launch(new,code)
    observe(120,lambda:any(r.get('command',{}).get('label')=='network-chooser' for r in _report(runs[new])),'replacement waits')
    # The browser step takes about eleven seconds before the join is sent.
    observe(max(0,11-delay))
    subprocess.run(['taskkill.exe','/F','/PID',str(pid)],check=True,capture_output=True)
    children.pop(old).wait(timeout=90);runs.pop(old)
    record['guest_ended_at']=round(time.monotonic()-started,1)
    print('Rejoin guest ended',record['guest_ended_at'],flush=True)
    if reload_between:reload_host('host reload without guest')
    def playing():
        state=current(new)
        return state.get('scene')==current('host').get('scene') and state.get('game_state')==7 and state.get('network_phase')==15 and (state.get('local_player') or {}).get('health',0)>0
    observe(120,playing,'player joins')
    observe(45,None,'both play on')
    reload_host('host reload together')
    observe(60,playing,'playable after reload')
    record['final']={role:state_line(current(role)) for role in runs}
    return record


def _report(run):
    try:return json.loads((run/'report.json').read_text())
    except (OSError,ValueError):return []
