/* Loose physics props (type 80, for example barrels). Every network game locks
   them against the Uplink at 6B02F, because the original never sends where they
   are. Story unlocks them and shares them: the host's copy counts, except while
   a guest's Uplink holds one and until that throw has come to rest. */
#ifdef _WIN32
extern void sub_000AE830(void),sub_000B0FB0(void),sub_000BD650(void),sub_0024E580(void);
#define STORY_PROP_MAGIC 0x31505250u
#define STORY_PROP_TYPE 0x80u
/* Mission3's shell machine: model460 is carried like a barrel. Doors with callback
   1FBE20 break only under its blast, which runs on the host, so they report it. */
#define STORY_PROP_SHELL 0x460u
static int story_prop_shell(uint32_t entity)
{return WORD_AT(entity+0x20u)==1u && (WORD_AT(entity+0x94u)&0xffffu)==STORY_PROP_SHELL;}
static int story_prop_door(uint32_t entity)
{return WORD_AT(entity+0x20u)==4u && WORD_AT(entity+0x19cu)==0x001fbe20u;}
enum {STORY_PROP_COUNT=96u,STORY_PROP_STEP=2u,STORY_PROP_REFRESH=6u,STORY_PROP_FRESH=30u,STORY_PROP_THROW=300u,STORY_PROP_SETTLE=10u};
enum {STORY_PROP_HELD=1u,STORY_PROP_MOVING=2u,STORY_PROP_BROKEN=4u,STORY_PROP_GONE=8u};
typedef struct StoryPropState {uint32_t magic,match,serial,key,slot,flags;PcRigidBodyState physical;} StoryPropState;
_Static_assert(sizeof(StoryPropState)+4u<=256u,"Story prop message bound");
typedef struct StoryProp {
    uint32_t key,entity,seen,sent_tick,claim,settle,heard_tick,heard[4];
    unsigned char alive,broken,claimed,fresh,rested,shell;
    StoryPropState sent,heard_state;
} StoryProp;
static StoryProp story_props[STORY_PROP_COUNT];
static uint32_t story_prop_serial,story_prop_tick,story_prop_refresh_tick,story_prop_next;
static int story_prop_replay;
/* Breakable scenery (type 1 with the stock damage callback BD650, or 1F0F30 which
   only jumps to it), for example Mission 4's crates. A guest's hits run on the host
   and the broken object stays in the pool, so nothing else tells the guest: its
   whole copy kept blocking the way. The host names each one that broke. */
#define STORY_BREAK_MAGIC 0x314b5242u
typedef struct StoryBreak {uint32_t magic,match,key;} StoryBreak;
enum {STORY_BREAK_WHOLE=1u,STORY_BREAK_BROKEN=2u,STORY_BREAK_PENDING=64u};
static uint32_t story_break_ids[16384],story_break_pending[STORY_BREAK_PENDING];
static unsigned char story_break_state[16384];
static uint32_t story_break_tick,story_break_next;
static unsigned story_break_count;
static void story_break_reset(void)
{
    memset(story_break_state,0,sizeof story_break_state);
    story_break_tick=story_break_next=0;story_break_count=0;
}
static int story_break_whole(uint32_t entity)
{
    const uint32_t callback=WORD_AT(entity+0x19cu);
    return WORD_AT(entity+0x20u)==1u && !(WORD_AT(entity+0x28u)&0x80000000u) &&
        (callback==0x000bd650u || callback==0x001f0f30u) && story_tank_get(entity+0x1ccu)>0.f;
}
static int story_break_receive(uint32_t peer,uint32_t payload,uint32_t length)
{
    if(WORD_AT(payload)!=STORY_BREAK_MAGIC) return 0;
    if(!story_world_session() || WORD_AT(0x0076b140u)!=2u || WORD_AT(0x007de30cu)!=7u || length<sizeof(StoryBreak) ||
       length>sizeof(StoryBreak)+4u || !guest_writable(payload,sizeof(StoryBreak)) || !guest_writable(peer,4u) ||
       WORD_AT(peer)!=WORD_AT(0x00774040u)) return 1;
    const uint32_t key=WORD_AT(payload+8u);
    if(WORD_AT(payload+4u)!=story_npc_match() || !key || story_break_count>=STORY_BREAK_PENDING) return 1; /* repeated below */
    story_break_pending[story_break_count++]=key;
    return 1;
}
static void story_break_send(uint32_t entity,uint32_t reliable)
{
    const StoryBreak s={STORY_BREAK_MAGIC,story_npc_match(),story_world_key(entity)};
    if(s.key) story_tank_send(&s,(uint32_t)sizeof s,reliable);
}
/* The original's own break, as an ordinary hit (kind 1) without a source. The
   destroyed callback (+158) belongs to the host: it may drop items or run a script. */
static void story_break_replay(uint32_t entity)
{
    const uint32_t frame=g_esp,context=frame-512u,destroyed=WORD_AT(entity+0x158u);
    memset((void *)((uintptr_t)context+g_xbox_mem_offset),0,0x60u);
    WORD_AT(context)=entity;WORD_AT(context+0x18u)=1u;WORD_AT(context+0x20u)=0x461c4000u;
    WORD_AT(entity+0x158u)=0;g_esp=frame-1024u;guest_call(sub_000BD650,1,context);g_esp=frame;
    WORD_AT(entity+0x158u)=destroyed;
}
static void story_break_frame(uint32_t pool,uint32_t count,uint32_t tick,uint32_t role)
{
    if(role==2u) {
        for(unsigned i=0;i<story_break_count;i++) {
            const uint32_t entity=pc_story_network_world_entity(story_break_pending[i]);
            if(entity && story_break_whole(entity)) story_break_replay(entity);
        }
        story_break_count=0;return;
    }
    for(unsigned i=0;i<count;i++) {
        const uint32_t entity=pool+i*0x2e8u,id=WORD_AT(entity+0x2cu);
        if(story_break_state[i] && (story_break_ids[i]!=id || WORD_AT(entity+0x28u)&0x80000000u)) story_break_state[i]=0;
        if(story_break_whole(entity)) {story_break_state[i]=STORY_BREAK_WHOLE;story_break_ids[i]=id;}
        else if(story_break_state[i]==STORY_BREAK_WHOLE &&
                (!(story_tank_get(entity+0x1ccu)>0.f) || WORD_AT(entity+0x19cu)==0x00172170u)) { /* BD9E7: loose debris gets life again */
            story_break_state[i]=STORY_BREAK_BROKEN;story_break_send(entity,1u);
        }
    }
    /* One at a time again, for a guest that was loading. */
    if(!count || tick-story_break_tick<STORY_PROP_REFRESH) return;
    story_break_tick=tick;
    for(unsigned i=0;i<count;i++) {
        const uint32_t slot=story_break_next++%count;
        if(story_break_state[slot]==STORY_BREAK_BROKEN) {story_break_send(pool+slot*0x2e8u,0u);break;}
    }
}
#define STORY_HELI_MAGIC 0x314c4548u
typedef struct StoryHeli {uint32_t magic,match,hits;} StoryHeli;
/* Mission 4's helicopter counts homing hits in 78B680 and crashes at the third.
   Only the host's hits count, so the host shares the number and the guest gives
   its own copy the missing hits; the crash then runs there as in the original.
   78B600 is its state: 7 fights, 8 crashes, 9 is gone. */
#define STORY_HELI_STATE WORD_AT(0x0078b600u)
#define STORY_HELI_HITS WORD_AT(0x0078b680u)
static uint32_t story_heli_wanted,story_heli_sent,story_heli_tick;
static int story_heli_receive(uint32_t peer,uint32_t payload,uint32_t length)
{
    if(WORD_AT(payload)!=STORY_HELI_MAGIC) return 0;
    if(!story_world_session() || WORD_AT(0x0076b140u)!=2u || WORD_AT(0x007de30cu)!=7u || length<sizeof(StoryHeli) ||
       length>sizeof(StoryHeli)+4u || !guest_writable(payload,sizeof(StoryHeli)) || !guest_writable(peer,4u) ||
       WORD_AT(peer)!=WORD_AT(0x00774040u)) return 1;
    if(WORD_AT(payload+4u)==story_npc_match() && WORD_AT(payload+8u)<=3u) story_heli_wanted=WORD_AT(payload+8u);
    return 1;
}
static void story_heli_frame(uint32_t pool,uint32_t count,uint32_t tick,uint32_t role)
{
    const uint32_t state=STORY_HELI_STATE,hits=STORY_HELI_HITS;
    if(role==1u) {
        /* Mission 4 has two. After the first(state9) its number must not reach the next. */
        if((state!=7u && state!=8u) || hits>3u) return;
        const uint32_t changed=hits!=story_heli_sent;
        if(!changed && (!hits || tick-story_heli_tick<30u)) return; /* repeated for a guest that was loading */
        const StoryHeli s={STORY_HELI_MAGIC,story_npc_match(),hits};
        story_heli_sent=hits;story_heli_tick=tick;story_tank_send(&s,(uint32_t)sizeof s,changed);return;
    }
    if(!story_heli_wanted) return;
    for(unsigned i=0;i<count;i++) {
        const uint32_t entity=pool+i*0x2e8u;
        if((WORD_AT(entity+0x28u)&0x80000000u) || !story_world_heli(entity)) continue;
        if(state!=7u || hits>=story_heli_wanted) return;
        const uint32_t frame=g_esp,context=frame-512u;
        memset((void *)((uintptr_t)context+g_xbox_mem_offset),0,0x60u);
        WORD_AT(context)=entity;WORD_AT(context+0x18u)=0x2au;
        g_esp=frame-1024u;guest_call(sub_0024E580,1,context);g_esp=frame;return; /* one hit a frame */
    }
    story_heli_wanted=0; /* that one is gone */
}
static void story_prop_reset(void)
{
    story_break_reset();story_heli_wanted=story_heli_sent=story_heli_tick=0;
    memset(story_props,0,sizeof story_props);
    /* The serial goes on: the other peer may not have reset yet. */
    story_prop_tick=story_prop_refresh_tick=story_prop_next=0;story_prop_replay=0;
}
static void story_prop_rejoined(unsigned slot)
{if(slot<4u) for(unsigned i=0;i<STORY_PROP_COUNT;i++) story_props[i].heard[slot]=0;}
static StoryProp *story_prop_find(uint32_t key,int add)
{
    for(unsigned i=0;key && i<STORY_PROP_COUNT;i++) {
        if(story_props[i].key==key) return &story_props[i];
        if(!story_props[i].key) {if(!add) return 0;story_props[i].key=key;return &story_props[i];}
    }
    return 0;
}
static unsigned story_prop_slot(void)
{for(unsigned slot=0;slot<4u;slot++) if(story_shots_owned(slot)) return slot;return 0u;}
/*+2E4 names the character whose Uplink pulls this prop,+2DC its strength. */
static int story_prop_held(uint32_t entity)
{
    const uint32_t id=WORD_AT(entity+0x2e4u),pool=WORD_AT(0x0072f5e8u),contexts=WORD_AT(0x007b0c48u);
    if(!id || !(story_tank_get(entity+0x2dcu)>0.f) || (id>>22)>=WORD_AT(0x007b4facu)) return 0;
    const uint32_t holder=pool+(id>>22)*0x2e8u;
    if(!guest_writable(holder,0x2e8u) || WORD_AT(holder+0x2cu)!=id) return 0;
    for(unsigned slot=0;slot<4u;slot++)
        if(story_shots_owned(slot) && WORD_AT(holder+0x150u)==contexts+slot*0x1584u) return 1;
    return 0;
}
static float story_prop_distance(const float *a,const float *b)
{
    float most=0.f;
    for(unsigned i=0;i<3u;i++) if(fabsf(a[i]-b[i])>most) most=fabsf(a[i]-b[i]);
    return most;
}
static int story_prop_changed(const PcRigidBodyState *a,const PcRigidBodyState *b)
{
    if(a->present!=b->present || story_prop_distance(a->position,b->position)>.01f) return 1;
    for(unsigned i=0;i<9u;i++) if(fabsf(a->rotation[i]-b->rotation[i])>.02f) return 1;
    return 0;
}
static int story_prop_receive(uint32_t peer,uint32_t payload,uint32_t type,uint32_t length)
{
    if(type!=0x1eu || !guest_writable(payload,4u)) return 0;
    if(story_break_receive(peer,payload,length) || story_heli_receive(peer,payload,length)) return 1;
    if(WORD_AT(payload)!=STORY_PROP_MAGIC) return 0;
    if(!story_world_session() || length<sizeof(StoryPropState) || length>sizeof(StoryPropState)+4u ||
       !guest_writable(payload,sizeof(StoryPropState)) || !guest_writable(peer,0x40u)) return 1;
    StoryPropState s;memcpy(&s,(const void *)((uintptr_t)payload+g_xbox_mem_offset),sizeof s);
    const uint32_t role=WORD_AT(0x0076b140u);
    if(s.match!=story_npc_match() || !s.serial || !s.key || s.slot>=4u || s.flags>15u || !pc_rigid_body_valid(&s.physical)) return 1;
    if(role==1u) {if(story_peer_slot(peer)!=s.slot || (s.flags&(STORY_PROP_BROKEN|STORY_PROP_GONE)) || !s.physical.present) return 1;}
    else if(role!=2u || WORD_AT(peer)!=WORD_AT(0x00774040u)) return 1;
    /* The host only follows a guest for a prop it has itself. */
    StoryProp *p=story_prop_find(s.key,role==2u);
    const unsigned from=role==1u?s.slot:0u;
    if(!p || (p->heard[from] && (int32_t)(s.serial-p->heard[from])<=0)) return 1;
    p->heard[from]=s.serial;p->heard_state=s;p->heard_tick=WORD_AT(0x007de318u);p->fresh=1;
    return 1;
}
static void story_prop_send(StoryProp *p,const PcRigidBodyState *physical,uint32_t flags,uint32_t reliable)
{
    StoryPropState s;memset(&s,0,sizeof s);
    s.magic=STORY_PROP_MAGIC;s.match=story_npc_match();s.key=p->key;s.slot=story_prop_slot();s.flags=flags;s.physical=*physical;
    if(!++story_prop_serial) ++story_prop_serial;
    s.serial=story_prop_serial;
    story_tank_send(&s,(uint32_t)sizeof s,reliable);p->sent=s;p->sent_tick=WORD_AT(0x007de318u);
}
/* The original's own destruction, without damage: the host's blast arrives by itself. */
static void story_prop_break(StoryProp *p)
{
    const uint32_t frame=g_esp,entity=p->entity,context=frame-512u;
    p->broken=1;
    const int door=story_prop_door(entity);
    if((!door && WORD_AT(entity+0x19cu)!=0x000ae830u) || !(story_tank_get(entity+0x1ccu)>0.f) ||
       frame<2048u || !guest_writable(frame-2048u,2048u)) return;
    GuestRegisters saved;save_registers(&saved);
    memset((void *)((uintptr_t)context+g_xbox_mem_offset),0,0x60u);
    WORD_AT(context)=entity;WORD_AT(context+0x18u)=0x17u;g_esp=frame-1024u;
    /* 1FBE75's own arguments; its source test needs the host's shell entity.
       B0FC7 ignores a hit whose damage does not exceed the door's life. */
    if(door) {WORD_AT(context+0x20u)=0x461c4000u;guest_call(sub_000B0FB0,4,context,2u,0x7cu,0x461c4000u);}
    else {story_prop_replay=1;guest_call(sub_000AE830,1,context);story_prop_replay=0;}
    restore_registers(&saved);
}
static void story_prop_publish(StoryProp *p,int held,uint32_t tick)
{
    PcRigidBodyState now;pc_rigid_body_capture(&now,p->entity);
    if(!now.present) return;
    const int changed=story_prop_changed(&now,&p->sent.physical),moving=story_prop_distance(now.position,p->sent.physical.position)>.01f;
    if(held || (p->sent.key && moving)) p->settle=tick;
    if(tick-p->sent_tick<STORY_PROP_STEP && p->sent.key) return;
    const int active=held || story_elapsed(tick,p->settle)<STORY_PROP_SETTLE;
    const uint32_t flags=(held?STORY_PROP_HELD:0u)|(active?STORY_PROP_MOVING:0u)|
        (p->broken && WORD_AT(0x0076b140u)==1u?STORY_PROP_BROKEN:0u);
    if(changed) {story_prop_send(p,&now,flags,0u);p->rested=0;}
    else if(active) {if(held) story_prop_send(p,&now,flags,0u);}
    else if(!p->rested) {story_prop_send(p,&now,flags,1u);p->rested=1;} /* the final place must arrive */
}
static void story_prop_follow(StoryProp *p,uint32_t tick)
{
    const StoryPropState *s=&p->heard_state;
    if(!s->key || !s->physical.present) return;
    const int resting=!(s->flags&STORY_PROP_MOVING),fresh=p->fresh;
    /* Between two messages the local simulation moves it on. At rest it must stay. */
    if(!fresh && (!resting || story_elapsed(tick,p->settle)<STORY_PROP_SETTLE)) return;
    p->fresh=0;
    if(resting) {
        /* Authored barrels sleep slightly inside the floor. Setting one wakes it
           and the floor throws it up, so leave it alone or put it to sleep again. */
        PcRigidBodyState now;pc_rigid_body_capture(&now,p->entity);
        if(!now.present || !story_prop_changed(&now,&s->physical)) return;
    }
    p->settle=tick;
    if(pc_rigid_body_present(p->entity,&s->physical) && resting) pc_rigid_body_pause(p->entity);
}
static void story_prop_frame(void)
{
    if(!story_world_session() || WORD_AT(0x007de30cu)!=7u) return;
    const uint32_t tick=WORD_AT(0x007de318u),role=WORD_AT(0x0076b140u),frame=g_esp;
    const uint32_t pool=WORD_AT(0x0072f5e8u),count=WORD_AT(0x007b4facu);
    if(tick==story_prop_tick || (role!=1u && role!=2u) || !pool || count>16384u || !guest_writable(pool,count*0x2e8u) ||
       frame<4096u || !guest_writable(frame-4096u,4096u)) return;
    story_prop_tick=tick;if(!story_prop_refresh_tick) story_prop_refresh_tick=tick;
    for(unsigned i=0;i<STORY_PROP_COUNT;i++) story_props[i].alive=0;
    for(unsigned i=0;i<count;i++) {
        const uint32_t entity=pool+i*0x2e8u;
        if(WORD_AT(entity+0x28u)&0x80000000u) continue;
        if(story_world_heli(entity)) continue; /* flies by its own script, not as a loose prop */
        const int shell=story_prop_shell(entity);
        if(WORD_AT(entity+0x20u)!=STORY_PROP_TYPE && !shell && !story_prop_door(entity)) continue;
        StoryProp *p=story_prop_find(story_world_key_in_pool(entity,pool,count),1);
        if(!p || p->alive) continue;
        if(p->entity!=entity || p->seen!=WORD_AT(entity+0x2cu)) { /* built anew */
            p->broken=p->claimed=p->fresh=p->rested=0;p->sent.key=p->heard_state.key=p->heard_state.flags=0;
        }
        p->alive=1;p->shell=(unsigned char)shell;p->entity=entity;p->seen=WORD_AT(entity+0x2cu);
    }
    GuestRegisters saved;save_registers(&saved);
    story_break_frame(pool,count,tick,role);story_heli_frame(pool,count,tick,role);
    for(unsigned i=0;i<STORY_PROP_COUNT && story_props[i].key;i++) {
        StoryProp *p=&story_props[i];
        if(!p->alive) continue;
        const int heard=p->heard_state.key && story_elapsed(tick,p->heard_tick)<=STORY_PROP_FRESH;
        if(role==1u) {
            if(!p->broken && !(story_tank_get(p->entity+0x1ccu)>0.f)) {
                PcRigidBodyState now;pc_rigid_body_capture(&now,p->entity);
                p->broken=1;story_prop_send(p,&now,STORY_PROP_BROKEN,1u);
            }
            if(story_prop_door(p->entity)) continue;
            const int held=story_prop_held(p->entity);
            if(!held && heard && (p->fresh || (p->heard_state.flags&STORY_PROP_MOVING))) story_prop_follow(p,tick);
            story_prop_publish(p,held,tick);
            continue;
        }
        if(p->heard_state.flags&STORY_PROP_GONE) {
            p->heard_state.flags=0;story_world_replay=1;guest_call(sub_000A9070,1,p->entity);story_world_replay=0;p->alive=0;continue;
        }
        if((p->heard_state.flags&STORY_PROP_BROKEN) && !p->broken) story_prop_break(p); /* the wreck stays shared */
        if(story_prop_door(p->entity)) continue;
        /* Two players pull at once: the host's hold wins. */
        const int held=story_prop_held(p->entity) && !(heard && p->heard_state.slot==0u && (p->heard_state.flags&STORY_PROP_HELD));
        if(held) {p->claimed=1;p->claim=tick;p->rested=0;}
        if(p->claimed) {
            story_prop_publish(p,held,tick);
            if(p->rested || story_elapsed(tick,p->claim)>STORY_PROP_THROW) {p->claimed=0;p->settle=tick;p->heard_state.key=0;}
            p->fresh=0;
        } else story_prop_follow(p,tick);
    }
    /* One prop at a time again, for lost messages and late joiners. */
    if(role==1u && tick-story_prop_refresh_tick>=STORY_PROP_REFRESH) {
        story_prop_refresh_tick=tick;
        for(unsigned i=0;i<STORY_PROP_COUNT;i++) {
            StoryProp *p=&story_props[story_prop_next++%STORY_PROP_COUNT];
            if(!p->key || !p->sent.key || (!p->alive && (!p->broken || p->shell))) continue; /* the next shell has this key */
            const PcRigidBodyState physical=p->sent.physical;
            story_prop_send(p,&physical,p->alive?p->sent.flags:STORY_PROP_GONE,0u);break;
        }
    }
    restore_registers(&saved);
}
#endif
/* Body creation asks 3533F0 "network game?" at 6B02F before it locks the prop. */
int pc_story_network_prop_unlocked(uint32_t caller,uint32_t entity)
{
#ifdef _WIN32
    return caller==0x0006b034u && story_network_session() && guest_writable(entity,0x2e8u) &&
        WORD_AT(entity+0x20u)==STORY_PROP_TYPE;
#else
    (void)caller;(void)entity;return 0;
#endif
}
