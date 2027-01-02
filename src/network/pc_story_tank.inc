/* Mission2's tank keeps its whole state machine in globals at78B560..5C8 and
   chooses goals with each peer's own random stream, so every player fought a
   tank in a different place. The host's tank decides. A guest keeps running
   the original update for motion between snapshots, sound and gunfire, but
   never damages the tank or ends the fight by itself. */
#ifdef _WIN32
#include "../gameplay/pc_native_tank.h"
#include "../gameplay/pc_native_object_motion.h"
extern void sub_0020D810_gen(void),sub_00255EF0(void),sub_001E4030(void),sub_000462B0(void);
#define STORY_TANK_NAME 0x54414e4bu
#define STORY_TANK_MODEL 0x281u
#define STORY_TANK_MAGIC 0x314b4e54u
#define STORY_TANK_HIT_MAGIC 0x31544854u
#define STORY_TANK_WAKE WORD_AT(0x0078b58cu)
#define STORY_TANK_STATE WORD_AT(0x0078b594u)
#define STORY_TANK_GUN 0x0051b9c8u /* five guns, 4C bytes each; the last is the cannon */
#define STORY_TANK_TRACK 0x0051b998u /* two tracks, 18 bytes each */
enum {STORY_TANK_IDLE=1u,STORY_TANK_DRIVE=3u,STORY_TANK_HATCH=9u,STORY_TANK_DEAD=10u};
typedef struct StoryTank {
    uint32_t magic,match,serial,state;
    uint32_t timer,delay,burst,volley,closed; /*59C,5A0,5C0,5AC,5BC */
    float goal[2],position[3],angles[3],health,maximum;
    float track[2],gun[5][2];
    uint32_t reload[5];
} StoryTank;
typedef struct StoryTankHit {uint32_t magic,match,serial,target,part;float position[3],normal[3];} StoryTankHit;
_Static_assert(sizeof(StoryTank)+4u<=256u,"Story tank sender limit");
static const uint32_t story_tank_words[5]={0x0078b59cu,0x0078b5a0u,0x0078b5c0u,0x0078b5acu,0x0078b5bcu};
static const uint32_t story_tank_angles[3]={0xc0u,0x70u,0xc8u};
static StoryTank story_tank_state;
static uint32_t story_tank_entity,story_tank_serial,story_tank_applied,story_tank_tick,story_tank_sent_state;
static uint32_t story_tank_left,story_tank_left_tick,story_tank_hit_serial,story_tank_hits_seen[4];
static StoryTankHit story_tank_hits[8];
static unsigned story_tank_hit_count;
static int story_tank_replay;
static void story_tank_reset(void)
{
    memset(&story_tank_state,0,sizeof story_tank_state);memset(story_tank_hits_seen,0,sizeof story_tank_hits_seen);
    story_tank_entity=story_tank_serial=story_tank_applied=story_tank_tick=story_tank_sent_state=0;
    story_tank_left=story_tank_left_tick=story_tank_hit_serial=story_tank_hit_count=0;story_tank_replay=0;
}
/* The host's player table names the peer behind each human slot. */
static unsigned story_peer_slot(uint32_t peer)
{
    for(unsigned slot=0;peer && slot<story_npc_humans() && slot<4u;slot++)
        if((WORD_AT(0x0077728cu+slot*0x124u)&1u) && WORD_AT(0x00777244u+slot*0x124u)==peer) return slot;
    return UINT32_MAX;
}
static void story_tank_rejoined(unsigned slot) {if(slot<4u) story_tank_hits_seen[slot]=0;}
static float story_tank_get(uint32_t address)
{float value;memcpy(&value,(const void *)((uintptr_t)address+g_xbox_mem_offset),4u);return value;}
static void story_tank_put(uint32_t address,float value)
{memcpy((void *)((uintptr_t)address+g_xbox_mem_offset),&value,4u);}
static int story_tank_is(uint32_t entity)
{
    return guest_writable(entity,0x2e8u) && WORD_AT(entity+0x20u)==0x8000000u && WORD_AT(entity+0x60u)==STORY_TANK_NAME &&
        (WORD_AT(entity+0x94u)&65535u)==STORY_TANK_MODEL;
}
/*255C20 leaves the hull and turret where the tank was, keeps the hull in78B5B8
   and parks the tank at0,20,0. Each peer's tank may be half a metre apart. */
static uint32_t story_tank_wreck(void)
{
    const uint32_t wreck=WORD_AT(0x0078b5b8u);
    return STORY_TANK_STATE==STORY_TANK_DEAD && guest_writable(wreck,0x2e8u) &&
        (WORD_AT(wreck+0x94u)&65535u)==0x298u && !(WORD_AT(wreck+0x28u)&0x80000000u)?wreck:0u;
}
static int story_tank_parked(const float *position) {return position[0]==0.f && position[1]==20.f && position[2]==0.f;}
static int story_tank_valid(const StoryTank *s)
{
    if(s->magic!=STORY_TANK_MAGIC || !s->serial || !s->state || s->state>STORY_TANK_DEAD ||
       s->timer>1000000u || s->delay>1000000u || s->volley>1u || s->closed>1000000u) return 0;
    const float *values=s->goal;
    for(unsigned i=0;i<2u+3u+3u+2u+2u+10u;i++) if(!isfinite(values[i]) || fabsf(values[i])>100000.f) return 0;
    return s->maximum>0.f;
}
static int story_tank_receive(uint32_t peer,uint32_t payload,uint32_t type,uint32_t length)
{
    if(type!=0x1eu || !guest_writable(payload,4u)) return 0;
    const uint32_t magic=WORD_AT(payload),role=WORD_AT(0x0076b140u);
    if(magic!=STORY_TANK_MAGIC && magic!=STORY_TANK_HIT_MAGIC) return 0;
    const uint32_t size=magic==STORY_TANK_MAGIC?(uint32_t)sizeof(StoryTank):(uint32_t)sizeof(StoryTankHit);
    if(!story_world_session() || length<size || length>size+4u || !guest_writable(payload,size) || !guest_writable(peer,0x40u)) return 1;
    if(magic==STORY_TANK_MAGIC) {
        StoryTank s;memcpy(&s,(const void *)((uintptr_t)payload+g_xbox_mem_offset),sizeof s);
        if(role==2u && WORD_AT(peer)==WORD_AT(0x00774040u) && s.match==story_npc_match() && story_tank_valid(&s) &&
           (int32_t)(s.serial-story_tank_state.serial)>0) story_tank_state=s;
        return 1;
    }
    StoryTankHit h;memcpy(&h,(const void *)((uintptr_t)payload+g_xbox_mem_offset),sizeof h);
    const unsigned slot=story_peer_slot(peer);
    if(role!=1u || h.match!=story_npc_match() || !h.serial || slot>=4u || story_shots_owned(slot) ||
       (h.target!=STORY_TANK_NAME && h.target!=0x434d4452u) || h.part>255u ||
       (int32_t)(h.serial-story_tank_hits_seen[slot])<=0 || story_tank_hit_count>=8u) return 1;
    for(unsigned i=0;i<3u;i++) if(!isfinite(h.position[i]) || fabsf(h.position[i])>100000.f ||
        !isfinite(h.normal[i]) || fabsf(h.normal[i])>100.f) return 1;
    story_tank_hits_seen[slot]=h.serial;story_tank_hits[story_tank_hit_count++]=h;return 1;
}
static void story_tank_send(const void *data,uint32_t size,uint32_t reliable)
{
    const uint32_t frame=g_esp,node=WORD_AT(0x00774028u),buffer=frame-512u;
    if(frame<2048u || !guest_writable(frame-2048u,2048u) || !guest_writable(node,0x35u)) return;
    GuestRegisters saved;save_registers(&saved);
    WORD_AT(buffer)=0;memcpy((void *)((uintptr_t)(buffer+4u)+g_xbox_mem_offset),data,size);
    g_esp=frame-1024u;guest_call(sub_00353A90,5,node,0x1eu,buffer,size+4u,reliable);restore_registers(&saved);
}
static void story_tank_publish(uint32_t tank)
{
    if(!STORY_TANK_WAKE || !STORY_TANK_STATE) return;
    const uint32_t tick=WORD_AT(0x007de318u),changed=STORY_TANK_STATE!=story_tank_sent_state;
    if(!changed && tick-story_tank_tick<(STORY_TANK_STATE==STORY_TANK_DEAD?60u:3u)) return;
    StoryTank s;memset(&s,0,sizeof s);
    s.magic=STORY_TANK_MAGIC;s.match=story_npc_match();s.serial=story_tank_serial+1u;if(!s.serial) s.serial=1u;
    s.state=STORY_TANK_STATE;
    uint32_t *words=&s.timer;for(unsigned i=0;i<5u;i++) words[i]=WORD_AT(story_tank_words[i]);
    s.goal[0]=story_tank_get(0x0078b580u);s.goal[1]=story_tank_get(0x0078b588u);
    const uint32_t wreck=story_tank_wreck(),place=wreck?wreck:tank;
    for(unsigned i=0;i<3u;i++) {s.position[i]=story_tank_get(place+0x64u+i*4u);s.angles[i]=story_tank_get(place+story_tank_angles[i]);}
    s.health=story_tank_get(tank+0x1ccu);s.maximum=story_tank_get(tank+0x1d8u);
    for(unsigned i=0;i<2u;i++) s.track[i]=story_tank_get(STORY_TANK_TRACK+i*0x18u+0x14u);
    for(unsigned i=0;i<5u;i++) {
        const uint32_t gun=STORY_TANK_GUN+i*0x4cu;
        s.gun[i][0]=story_tank_get(gun);s.gun[i][1]=story_tank_get(gun+0xcu);s.reload[i]=WORD_AT(gun+0x1cu);
    }
    if(!story_tank_valid(&s)) return;
    story_tank_serial=s.serial;story_tank_tick=tick;story_tank_sent_state=s.state;
    story_tank_send(&s,(uint32_t)sizeof s,changed || !(s.serial%20u) || s.state==STORY_TANK_DEAD);
}
/*255EF0 is the original damage step: it opens the hatch, or destroys the tank
   once no health is left, together with the wreck, explosions and music. */
static void story_tank_step(uint32_t tank,float damage)
{
    uint32_t bits;memcpy(&bits,&damage,4u);
    GuestRegisters saved;save_registers(&saved);story_tank_replay=1;
    guest_call(sub_00255EF0,3,tank,0u,bits);
    story_tank_replay=0;restore_registers(&saved);
}
static void story_tank_apply(uint32_t tank)
{
    const StoryTank *s=&story_tank_state;
    if(s->serial==story_tank_applied) return;
    story_tank_applied=s->serial;
    float error[3],distance=0.f;
    for(unsigned i=0;i<3u;i++) {error[i]=s->position[i]-story_tank_get(tank+0x64u+i*4u);distance+=error[i]*error[i];}
    if(s->state==STORY_TANK_DEAD) {
        if(STORY_TANK_STATE==STORY_TANK_DEAD) return;
        /* The wreck is solid: both peers need it in the same place. */
        if(!story_tank_parked(s->position)) for(unsigned i=0;i<3u;i++) {
            story_tank_put(tank+0x64u+i*4u,s->position[i]);story_tank_put(tank+story_tank_angles[i],s->angles[i]);
        }
        story_tank_put(tank+0x1ccu,1.f);story_tank_step(tank,1000.f);
        if(getenv("TSFP_STORY_TRACE")) fprintf(stderr,"[PC-STORY-TANK] guest destroyed state=%u\n",STORY_TANK_STATE);
        return;
    }
    if(STORY_TANK_STATE==STORY_TANK_DEAD) return;
    const uint32_t tick=WORD_AT(0x007de318u);
    /* The guest's own update may leave a state just before the host's snapshot
       from the same moment arrives. Do not replay that state's entry effects. */
    const int ahead=s->state!=STORY_TANK_STATE && s->state==story_tank_left && story_elapsed(tick,story_tank_left_tick)<15u;
    if(s->state==STORY_TANK_HATCH && STORY_TANK_STATE!=STORY_TANK_HATCH && !ahead) {
        WORD_AT(0x0078b5bcu)=0u;if(STORY_TANK_STATE==STORY_TANK_IDLE) STORY_TANK_STATE=STORY_TANK_DRIVE;
        story_tank_put(tank+0x1ccu,s->maximum);story_tank_step(tank,0.f);
    }
    if(!ahead) {
        STORY_TANK_STATE=s->state;
        const uint32_t *words=&s->timer;for(unsigned i=0;i<5u;i++) WORD_AT(story_tank_words[i])=words[i];
        story_tank_put(0x0078b580u,s->goal[0]);story_tank_put(0x0078b588u,s->goal[1]);
        for(unsigned i=0;i<5u;i++) WORD_AT(STORY_TANK_GUN+i*0x4cu+0x1cu)=s->reload[i];
    }
    /* Both tanks follow the same goal, so the usual error is one packet's
       travel. Ease it out; only a real separation is corrected at once. */
    const float share=distance>4.f?1.f:.35f;
    for(unsigned i=0;i<3u;i++) {
        story_tank_put(tank+0x64u+i*4u,story_tank_get(tank+0x64u+i*4u)+error[i]*share);
        const float angle=story_tank_get(tank+story_tank_angles[i]);
        story_tank_put(tank+story_tank_angles[i],angle+remainderf(s->angles[i]-angle,360.f)*share);
    }
    for(unsigned i=0;i<2u;i++) story_tank_put(STORY_TANK_TRACK+i*0x18u+0x14u,s->track[i]);
    for(unsigned i=0;i<5u;i++) {
        const uint32_t gun=STORY_TANK_GUN+i*0x4cu;const float yaw=story_tank_get(gun);
        story_tank_put(gun,yaw+remainderf(s->gun[i][0]-yaw,360.f)*share);
        story_tank_put(gun+0xcu,story_tank_get(gun+0xcu)+(s->gun[i][1]-story_tank_get(gun+0xcu))*share);
    }
    story_tank_put(tank+0x1ccu,s->health);story_tank_put(tank+0x1d8u,s->maximum);
}
/* The guest has no script that wakes its tank. Do what255550 does then. */
static void story_tank_wake(uint32_t tank)
{
    WORD_AT(tank+0x28u)|=1u;STORY_TANK_WAKE=1u;STORY_TANK_STATE=STORY_TANK_IDLE;
    WORD_AT(0x0078b5a0u)=WORD_AT(0x0078b5c0u)=0u;
    const uint32_t view=WORD_AT(0x007b0c7cu);if(guest_writable(view,0x1584u)) WORD_AT(view+0xff4u)=tank;
    GuestRegisters saved;save_registers(&saved);guest_call(sub_000462B0,1,3u);restore_registers(&saved);
}
static uint32_t story_tank_target(uint32_t name)
{
    const uint32_t pool=WORD_AT(0x0072f5e8u),count=WORD_AT(0x007b4facu);
    if(!pool || count>16384u || !guest_writable(pool,count*0x2e8u)) return 0;
    for(unsigned i=0;i<count;i++) {
        const uint32_t entity=pool+i*0x2e8u;
        if(WORD_AT(entity+0x60u)==name && !(WORD_AT(entity+0x28u)&0x80000000u)) return entity;
    }
    return 0;
}
/* Replay a guest's reported impact through the level's own impact routine. */
static void story_tank_hits_frame(void)
{
    const unsigned count=story_tank_hit_count;story_tank_hit_count=0;
    if(!count || !story_world_session() || WORD_AT(0x0076b140u)!=1u || WORD_AT(0x0079094cu)!=4u) return;
    const uint32_t frame=g_esp,shot=frame-1024u;
    if(frame<4096u || !guest_writable(frame-2048u,2048u)) return;
    GuestRegisters saved;save_registers(&saved);
    for(unsigned i=0;i<count;i++) {
        const StoryTankHit *h=&story_tank_hits[i];const uint32_t target=story_tank_target(h->target);
        if(!target || h->match!=story_npc_match()) continue;
        memset((void *)((uintptr_t)shot+g_xbox_mem_offset),0,512u);
        memcpy((void *)((uintptr_t)(shot+0x1cu)+g_xbox_mem_offset),h->position,12u);
        memcpy((void *)((uintptr_t)(shot+0x180u)+g_xbox_mem_offset),h->normal,12u);
        WORD_AT(shot+0x158u)=target;WORD_AT(shot+0x15cu)=h->part;
        g_esp=frame-1536u;story_tank_replay=1;guest_call(sub_001E4030,1,shot);story_tank_replay=0;
        if(getenv("TSFP_STORY_TRACE")) fprintf(stderr,"[PC-STORY-TANK] host applied guest impact target=%08X part=%u health=%.2f state=%u\n",
            h->target,h->part,(double)story_tank_get(target+0x1ccu),STORY_TANK_STATE);
    }
    restore_registers(&saved);
}
/* The host's tank decides who is hit. The guest's copy fires for show. */
static int story_tank_damage(uint32_t context)
{
    if(!story_tank_entity || !guest_writable(context,0x58u) || !story_world_session()) return 0;
    if(WORD_AT(context+4u)!=story_tank_entity && WORD_AT(context+8u)!=story_tank_entity) return 0;
    const uint32_t victim=WORD_AT(context);
    if(guest_writable(victim,0x154u) && WORD_AT(victim+0x150u) && getenv("TSFP_STORY_TRACE")) {
        static unsigned observations;
        if(observations++<64u) fprintf(stderr,"[PC-STORY-TANK] damage role=%u incoming=%u victim=%08X human=%08X kind=%u amount=%.3f\n",
            WORD_AT(0x0076b140u),WORD_AT(0x0076b170u),victim,
            WORD_AT(victim+0x150u),WORD_AT(context+0x14u),(double)story_tank_get(context+0x20u));
    }
    return WORD_AT(0x0076b140u)==2u && !WORD_AT(0x0076b170u);
}
/* US20D810 places its object from the tick counter and advances the counter
 * afterwards, so a new pose appears one call late. Settle it in the same call:
 * the second pass adds no ticks and only recomputes the pose. */
static void object_swing_settled(void)
{
    const uint32_t frame=g_esp,ticks=WORD_AT(0x004E7944u);
    sub_0020D810_gen();
    if(!ticks)return;
    g_esp=frame;WORD_AT(0x004E7944u)=0;
    sub_0020D810_gen();
    WORD_AT(0x004E7944u)=ticks;
}
void pc_native_object_motion(void (*original)(void),int kind)
{
    static PcObjectMotions motions;
    const uint32_t object=guest_writable(g_esp,8u)?WORD_AT(g_esp+4u):0u;
    if(!guest_writable(object,0x2e8u)) {original();return;}
    pc_object_motion_update(&motions,object,kind,&g_tsfp_native_step,
        kind==PC_OBJECT_MOTION_SWING && g_tsfp_native_timing_active?object_swing_settled:original);
}
#else
void pc_native_object_motion(void (*original)(void),int kind) {(void)kind;original();}
#endif
void pc_story_network_tank_update(void (*original)(void))
{
#ifdef _WIN32
    const uint32_t tank=guest_writable(g_esp,8u)?WORD_AT(g_esp+4u):0u,role=WORD_AT(0x0076b140u);
    static PcNativeTank pose;
    if(!story_tank_is(tank)) {original();return;}
    pc_native_tank_begin(&pose,tank);
    if(!story_world_session() || (role!=1u && role!=2u)) {
        pc_native_tank_run(&pose,tank,original);pc_native_tank_end(&pose,tank,&g_tsfp_native_step);return;
    }
    story_tank_entity=tank;
    if(role==1u) {
        pc_native_tank_run(&pose,tank,original);story_tank_publish(tank);
        pc_native_tank_end(&pose,tank,&g_tsfp_native_step);return;
    }
    if(!story_tank_state.serial || story_tank_state.match!=story_npc_match()) {g_esp+=4u;return;}
    if(!STORY_TANK_WAKE) story_tank_wake(tank);
    story_tank_apply(tank);
    const uint32_t before=STORY_TANK_STATE;
    pc_native_tank_run(&pose,tank,original);
    if(STORY_TANK_STATE!=before) {story_tank_left=before;story_tank_left_tick=WORD_AT(0x007de318u);}
    pc_native_tank_end(&pose,tank,&g_tsfp_native_step);
#else
    original();
#endif
}
/*1E4030 receives every shot that struck something in mission2. Only a hit on
   an open tank hatch or on the entity CMDR matters. The shot's owner reports it. */
void pc_story_network_tank_impact(void (*original)(void))
{
#ifdef _WIN32
    const uint32_t shot=guest_writable(g_esp,8u)?WORD_AT(g_esp+4u):0u,role=WORD_AT(0x0076b140u);
    if(story_tank_replay || !story_world_session() || !guest_writable(shot,0x18cu)) {original();return;}
    const uint32_t target=WORD_AT(shot+0x158u),pool=WORD_AT(0x007356d8u),actor=WORD_AT(shot+0x104u);
    const uint32_t name=guest_writable(target,0x2e8u)?WORD_AT(target+0x60u):0u;
    if(name!=STORY_TANK_NAME && name!=0x434d4452u) {original();return;}
    const unsigned slot=pool && actor>=pool && !((actor-pool)%0xea0u)?(actor-pool)/0xea0u:UINT32_MAX;
    const int owned=story_shots_owned(slot);
    if(role==1u) {
        if(slot<story_npc_humans() && !owned) {g_esp+=4u;return;} /* its owner reports this one */
        original();return;
    }
    if(role!=2u) {original();return;}
    if(owned && (name!=STORY_TANK_NAME || STORY_TANK_STATE==STORY_TANK_HATCH)) {
        StoryTankHit h;memset(&h,0,sizeof h);h.magic=STORY_TANK_HIT_MAGIC;h.match=story_npc_match();
        if(!++story_tank_hit_serial) ++story_tank_hit_serial;
        h.serial=story_tank_hit_serial;h.target=name;h.part=WORD_AT(shot+0x15cu);
        memcpy(h.position,(const void *)((uintptr_t)(shot+0x1cu)+g_xbox_mem_offset),12u);
        memcpy(h.normal,(const void *)((uintptr_t)(shot+0x180u)+g_xbox_mem_offset),12u);
        if(name!=STORY_TANK_NAME || (h.part>=15u && h.part<=17u)) story_tank_send(&h,(uint32_t)sizeof h,1u);
    }
    /* Show the hit at once, but leave the health to the host. */
    const float health=story_tank_get(target+0x1ccu);
    if(name==STORY_TANK_NAME) story_tank_put(target+0x1ccu,1000000.f);
    original();
    if(name==STORY_TANK_NAME) story_tank_put(target+0x1ccu,health);
#else
    original();
#endif
}
