/* Scotland's submarine crane (entity CCRA, state at its data pointer) reads the
   controls only on the operator's own peer (1E5300), so the other player's copy
   stood still and closed on empty air. The operator sends the controls' results;
   every copy then runs the original update (1E5EB0) on the same values. A missed
   grab is repaired by name, because both peers must drop the same gun. */
#ifdef _WIN32
extern void sub_0023FF20(void),sub_0015BA10(void);
#define STORY_CRANE_MAGIC 0x31415243u
#define STORY_CRANE_NAME 0x43435241u
#define STORY_CRANE_GUN 0x53547572u /* STur, the submarine's gun */
enum {STORY_CRANE_OPERATING=0x100000u,STORY_CRANE_STEP=3u,STORY_CRANE_TAIL=90u,STORY_CRANE_FRESH=45u};
typedef struct StoryCrane {uint32_t magic,match,slot,serial,active,fire,turn,held;float x,drop,z,spin,clamp;} StoryCrane;
static StoryCrane story_crane_state;
static uint32_t story_crane_serial,story_crane_applied,story_crane_tick,story_crane_seen_tick,story_crane_used,story_crane_sent_held;
static void story_crane_reset(void)
{
    memset(&story_crane_state,0,sizeof story_crane_state);
    story_crane_serial=story_crane_applied=story_crane_tick=story_crane_seen_tick=story_crane_used=story_crane_sent_held=0;
}
static uint32_t story_crane_held(uint32_t data)
{
    const uint32_t entity=WORD_AT(data+0x38u);
    if(!entity || !guest_writable(entity,0x2e8u)) return 0;
    if(WORD_AT(entity+0x20u)!=8u) return WORD_AT(entity+0x60u);
    const uint32_t actor=WORD_AT(entity+0x7cu);
    return guest_writable(actor,0xea0u)?WORD_AT(actor+0xbf0u):0u;
}
static int story_crane_held_name(uint32_t name)
{return !name || name==STORY_CRANE_GUN || name==0x54555231u || name==0x54555232u;} /* TUR1, TUR2 */
static unsigned story_crane_operator(void)
{
    for(unsigned slot=0;slot<4u;slot++)
        if(story_shots_owned(slot) && WORD_AT(WORD_AT(0x007b0c48u)+slot*0x1584u+0x114u)==STORY_CRANE_OPERATING) return slot;
    return UINT32_MAX;
}
static int story_crane_receive(uint32_t peer,uint32_t payload,uint32_t type,uint32_t length)
{
    if(type!=0x1eu || !guest_writable(payload,4u) || WORD_AT(payload)!=STORY_CRANE_MAGIC) return 0;
    if(!story_world_session() || length<sizeof(StoryCrane) || length>sizeof(StoryCrane)+4u ||
       !guest_writable(payload,sizeof(StoryCrane)) || !guest_writable(peer,0x40u)) return 1;
    StoryCrane s;memcpy(&s,(const void *)((uintptr_t)payload+g_xbox_mem_offset),sizeof s);
    const uint32_t role=WORD_AT(0x0076b140u);const float *values=&s.x;
    if(s.match!=story_npc_match() || !s.serial || s.slot>=4u || s.active>1u || s.fire>1u || s.turn>1u ||
       !story_crane_held_name(s.held) || story_shots_owned(s.slot)) return 1;
    for(unsigned i=0;i<5u;i++) if(!isfinite(values[i]) || fabsf(values[i])>1000.f) return 1;
    if(role==1u) {if(story_peer_slot(peer)!=s.slot) return 1;}
    else if(role!=2u || WORD_AT(peer)!=WORD_AT(0x00774040u)) return 1;
    if(s.slot==story_crane_state.slot && story_crane_state.serial && (int32_t)(s.serial-story_crane_state.serial)<=0) return 1;
    story_crane_state=s;story_crane_seen_tick=WORD_AT(0x007de318u);
    if(role==1u) story_tank_send(&s,(uint32_t)sizeof s,s.held!=0u); /* pass on to other guests */
    return 1;
}
static int story_crane_remote(void)
{
    return story_crane_state.serial && story_crane_state.match==story_npc_match() &&
        story_elapsed(WORD_AT(0x007de318u),story_crane_seen_tick)<=STORY_CRANE_FRESH;
}
static void story_crane_publish(uint32_t data,unsigned slot,uint32_t fire)
{
    const uint32_t tick=WORD_AT(0x007de318u),held=story_crane_held(data),name=story_crane_held_name(held)?held:0u;
    if(name==story_crane_sent_held && tick-story_crane_tick<STORY_CRANE_STEP) return;
    StoryCrane s;memset(&s,0,sizeof s);
    s.magic=STORY_CRANE_MAGIC;s.match=story_npc_match();s.slot=slot;
    if(!++story_crane_serial) ++story_crane_serial;
    s.serial=story_crane_serial;s.active=story_crane_operator()==slot;s.fire=fire;s.turn=WORD_AT(data+0x30u)!=0u;s.held=name;
    s.x=story_tank_get(data+4u);s.drop=story_tank_get(data+8u);s.z=story_tank_get(data+0xcu);
    s.spin=story_tank_get(data+0x1cu);s.clamp=story_tank_get(data+0x20u);
    story_tank_send(&s,(uint32_t)sizeof s,name!=story_crane_sent_held);
    story_crane_sent_held=name;story_crane_tick=tick;
}
static uint32_t story_crane_find(uint32_t name)
{
    GuestRegisters saved;save_registers(&saved);
    const uint32_t entity=guest_call(name==STORY_CRANE_GUN?sub_0023FF20:sub_0015BA10,1,name);
    restore_registers(&saved);return guest_writable(entity,0x2e8u)?entity:0u;
}
static void story_crane_hold(uint32_t data,const StoryCrane *s)
{
    const uint32_t entity=story_crane_find(s->held);
    if(!entity) return;
    WORD_AT(data)=3u;WORD_AT(data+0x38u)=entity;
    story_tank_put(data+0x3cu,story_tank_get(entity+0x70u)-s->spin*57.29577951f);
    story_tank_put(data+0x44u,story_tank_get(data+0x14u)-story_tank_get(entity+0x68u));
    if(s->held==STORY_CRANE_GUN && guest_writable(WORD_AT(entity+0x7cu),0xb0u)) WORD_AT(WORD_AT(entity+0x7cu)+0xacu)=6u;
}
#endif
void pc_story_network_crane_update(void (*original)(void))
{
#ifdef _WIN32
    const uint32_t crane=guest_writable(g_esp,8u)?WORD_AT(g_esp+4u):0u;
    const uint32_t data=story_world_session() && guest_writable(crane,0x2e8u) && WORD_AT(crane+0x60u)==STORY_CRANE_NAME?WORD_AT(crane+0x7cu):0u;
    if(!guest_writable(data,0x48u) || !WORD_AT(0x004e7944u)) {original();return;}
    const unsigned slot=story_crane_operator();
    static unsigned last;
    if(slot<4u) {story_crane_used=WORD_AT(0x007de318u);if(!story_crane_used) story_crane_used=1u;last=slot;story_crane_state.serial=0;}
    if(story_crane_used && story_elapsed(WORD_AT(0x007de318u),story_crane_used)<=STORY_CRANE_TAIL) {
        const uint32_t fire=WORD_AT(data+0x2cu)!=0u; /* the original clears it */
        original();story_crane_publish(data,last,fire);return;
    }
    if(!story_crane_remote()) {original();return;}
    const StoryCrane s=story_crane_state;
    if(s.serial!=story_crane_applied) {
        story_crane_applied=s.serial;
        story_tank_put(data+4u,s.x);story_tank_put(data+8u,s.drop);story_tank_put(data+0xcu,s.z);
        story_tank_put(data+0x1cu,s.spin);story_tank_put(data+0x20u,s.clamp);WORD_AT(data+0x30u)=s.turn;
    }
    WORD_AT(data+0x2cu)=s.fire;
    const uint32_t before=WORD_AT(data+0x38u);
    if(!s.held && !before && story_tank_get(data+0x20u)>0.9f) story_tank_put(data+0x20u,0.9f); /* the operator's claw decides */
    original();
    if(s.held && !WORD_AT(data+0x38u) && !before) story_crane_hold(data,&s);
#else
    original();
#endif
}
/*1E69E0 puts the local player on the crane. One player at a time. */
void pc_story_network_crane_enter(void (*original)(void))
{
#ifdef _WIN32
    if(story_world_session() && story_crane_remote() && story_crane_state.active) {g_esp+=4u;return;}
#endif
    original();
}
