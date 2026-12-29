"""Real death, Game Over and checkpoint retry, using ordinary player input only.

No health, result, checkpoint or menu state is written by this test. The host
must retry from Game Over; both peers must return alive to the same checkpoint.
"""
import json
import math


def state_line(state):
    local=state.get('local_player') or {}
    return dict(scene=state.get('scene'),game=state.get('game_state'),flags=state.get('result_flags'),
        failure=state.get('failure_timer'),contexts=state.get('context_states'),
        checkpoints=state.get('story_checkpoints'),phase=state.get('network_phase'),paused=state.get('paused'),
        tick=state.get('game_tick'),position=local.get('position'),health=local.get('health'))


def death_retry(runs,append,wait_for,checkpoints=1,victim=None):
    serial=0
    record=dict(rounds=[])

    def command(role,label,**step):
        nonlocal serial
        serial+=1;expected=serial
        append(role,label=label,probe_serial=expected,world_probe=True,**step)
        def completed():
            try:rows=json.loads((runs[role]/'report.json').read_text())
            except (OSError,ValueError):return None
            return next((s for s in reversed(rows) if s.get('command',{}).get('probe_serial')==expected),None)
        state=wait_for(completed,'Missing death/retry input '+label)
        print('Death/retry',role,label,state_line(state),flush=True)
        return state

    def current():
        states={}
        for role,run in runs.items():
            try:states[role]=json.loads((run/'current.json').read_text())
            except (OSError,ValueError):return None
        return states

    def reloads(role):return (runs[role]/'run0.err').read_text(errors='replace').count('[PC-STORY-RESTART]')

    def advanced(expected,before):
        states=current()
        return states if states and all(s.get('game_state')==7 and s.get('context_states')==[2]*len(runs) and
            s.get('network_phase')==15 and all(mask&expected==expected for mask in s.get('story_checkpoints') or [0]) and
            reloads(role)>before[role] for role,s in states.items()) else None

    # One checkpoint is retried twice; several checkpoints are retried once each.
    for number in range(max(2,checkpoints)):
        row={};record['rounds'].append(row)
        if 0<number<checkpoints:
            before={role:reloads(role) for role in runs}
            command('host','death-advance',keys=[112,13],gap=.15,wait=1)
            wait_for(lambda:advanced((1<<(number+1))-1,before),'Next native checkpoint did not become playable')
        if number<checkpoints:start={role:command(role,'death-start',wait=.3) for role in runs}
        row['start']={role:state_line(s) for role,s in start.items()}
        # The host's own weapon damages the guest through the original
        # friendly-fire path. Aim again before every burst.
        history=[]
        for shot in range(40):
            host=command('host','death-aim',wait=.1)
            guest=command('guest','death-target',wait=.05)
            if guest.get('game_state')!=7:break
            # Local position is the eye point, so aim below it. Stop instead of
            # emptying the weapon when several aimed bursts do no damage.
            history.append(guest['local_player']['health'])
            assert len(history)<5 or history[-1]<history[-5],('Aimed bursts do not hit the guest',history,state_line(host),state_line(guest))
            controls=json.loads((runs['host']/'controls.json').read_text())['mouse']
            local=host['local_player'];target=list(guest['local_player']['position']);target[1]-=.45
            delta=[a-b for a,b in zip(target,local['position'])]
            yaw=math.degrees(math.atan2(delta[0],delta[2]))
            pitch=math.degrees(math.atan2(delta[1],math.hypot(delta[0],delta[2])))
            motion=[round(math.remainder(local['look'][0]-yaw,360)/controls['sensitivity']),
                round((local['look'][1]-pitch)/controls['sensitivity'])*(-1 if controls.get('invert_y') else 1)]
            command('host','death-shot',mouse=motion,keys=[1]*6,hold_seconds=.08,gap=.12,wait=.1)
        row['game_over']={role:state_line(command(role,f'death-{number}-game-over',wait=6)) for role in runs}
        assert all(state['game']==8 for state in row['game_over'].values()),('Nobody died within the bounded attempt',row)
        assert not victim or row['game_over'][victim]['health']<=0,('The wrong player died',victim,row)
        before={role:reloads(role) for role in runs}
        row['menu']=state_line(command('host','death-retry',keys=[69],wait=2))
        def playable():
            states=current()
            return states if states and all(s.get('game_state')==7 and s.get('network_phase')==15 and
                s.get('context_states')==[2]*len(s.get('context_states') or [0]) and s.get('result_flags')==0 and
                (s.get('local_player') or {}).get('health',0)>0 and reloads(role)>before[role]
                for role,s in states.items()) else None
        wait_for(playable,'Retry did not return both players alive to the mission')
        after={role:command(role,f'death-{number}-after',wait=1) for role in runs}
        later={role:command(role,'death-later',wait=6) for role in runs}
        row['after']={role:state_line(s) for role,s in after.items()}
        row['later']={role:state_line(s) for role,s in later.items()}
        for role in runs:
            assert after[role]['story_checkpoints']==start[role]['story_checkpoints'],('Retry changed checkpoint',role,row)
            assert after[role]['scene']==start[role]['scene'],('Retry changed scene',role,row)
            # Missions may place a partner on either side of P1, so any human start counts.
            moved=min(math.dist(after[role]['local_player']['position'],s['local_player']['position']) for s in start.values())
            assert moved<4,('Retry spawned away from the checkpoint',role,moved,row)
            assert later[role]['game_state']==7 and later[role]['result_flags']==0 and later[role]['local_player']['health']>0,('Retry fell back into Game Over',role,row)
    return record
