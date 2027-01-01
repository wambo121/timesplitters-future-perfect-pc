/* The original link replicates shots from the weapon in hand, but not grenades
   thrown beside it, so the other player saw an explosion without a grenade.
   A charge held as the weapon was replayed with its shot, but along the copy's
   own aim: TNT stuck to another part of the wall. The thrower sends every
   launch as plain numbers and is the only one to launch. The copy uses the same original
   launcher and physics; damage still comes only from the thrower's request. */
#ifdef _WIN32
extern void sub_001B7680(void);
#define STORY_THROW_MAGIC 0x31574854u
typedef struct StoryThrow {
    uint32_t magic,match,slot,serial,tick,mode,part,option;
    float vectors[18]; /* six points and directions of the original launcher */
    uint32_t from_eye;float eye[3]; /* a local player's first step starts at the camera */
} StoryThrow;
_Static_assert(sizeof(StoryThrow)+4u<=256u,"Story throw sender limit");
static StoryThrow story_throw_queue[8];
static unsigned story_throw_count;
static uint32_t story_throw_sent[32],story_throw_seen[32];
static int story_throw_replaying;
static void story_throw_reset(void)
{
    memset(story_throw_queue,0,sizeof story_throw_queue);story_throw_count=0;story_throw_replaying=0;
    memset(story_throw_sent,0,sizeof story_throw_sent);memset(story_throw_seen,0,sizeof story_throw_seen);
}
static void story_throw_rejoined(unsigned slot) {if(slot<32u) story_throw_seen[slot]=0;}
/* Projectile flag400 marks the thrown kinds12..15 (grenades), flag200 the
   sticking kinds16..19 (mines and TNT, whose held mode is29). */
static int story_throw_kind(uint32_t mode,uint32_t part)
{
    const uint32_t modes=WORD_AT(0x004f9bacu);
    if(mode>=66u || part>1u || !modes || !guest_writable(modes+mode*0x29cu,0x29cu)) return 0;
    uint32_t launch=modes+mode*0x29cu+0x68u+part*0x7cu;
    if((int32_t)WORD_AT(launch)<0) launch=modes+mode*0x29cu+0x68u;
    const uint32_t kind=WORD_AT(launch+4u);
    return kind<64u && (WORD_AT(0x004deb54u+kind*64u)&0x600u);
}
static int story_throw_valid(const StoryThrow *s)
{
    if(s->magic!=STORY_THROW_MAGIC || s->slot>=32u || !s->serial || s->option>16u || s->from_eye>1u || !story_throw_kind(s->mode,s->part)) return 0;
    for(unsigned i=0;i<18u;i++) if(!isfinite(s->vectors[i]) || fabsf(s->vectors[i])>100000.f) return 0;
    for(unsigned i=0;i<3u;i++) if(!isfinite(s->eye[i]) || fabsf(s->eye[i])>100000.f) return 0;
    return 1;
}
static int story_throw_receive(uint32_t peer,uint32_t payload,uint32_t type,uint32_t length)
{
    if(type!=0x1eu || !guest_writable(payload,4u) || WORD_AT(payload)!=STORY_THROW_MAGIC) return 0;
    if(!story_shots_scope() || length<sizeof(StoryThrow) || length>sizeof(StoryThrow)+4u ||
       !guest_writable(payload,sizeof(StoryThrow)) || !guest_writable(peer,0x40u)) return 1;
    StoryThrow s;memcpy(&s,(const void *)((uintptr_t)payload+g_xbox_mem_offset),sizeof s);
    if(s.match!=story_npc_match() || !story_throw_valid(&s) || (int32_t)(s.serial-story_throw_seen[s.slot])<=0 ||
       story_shots_owned(s.slot) || story_throw_count>=8u) return 1;
    const uint32_t role=WORD_AT(0x0076b140u);
    if(role==1u) {if(story_peer_slot(peer)!=s.slot) return 1;}
    else if(role!=2u || WORD_AT(peer)!=WORD_AT(0x00774040u)) return 1;
    story_throw_seen[s.slot]=s.serial;story_throw_queue[story_throw_count++]=s;return 1;
}
static void story_throw_frame(void)
{
    const unsigned count=story_throw_count;story_throw_count=0;
    if(!count || !story_shots_scope()) return;
    const uint32_t frame=g_esp,pool=WORD_AT(0x007356d8u),role=WORD_AT(0x0076b140u);
    if(!pool || frame<4096u || !guest_writable(frame-2048u,2048u)) return;
    GuestRegisters saved;save_registers(&saved);
    for(unsigned i=0;i<count;i++) {
        const StoryThrow *s=&story_throw_queue[i];
        if(s->match!=story_npc_match()) continue;
        if(role==1u) story_tank_send(s,(uint32_t)sizeof *s,1u); /* pass on to other guests */
        const uint32_t actor=pool+s->slot*0xea0u;
        if(!guest_writable(actor,0xea0u)) continue;
        const uint32_t entity=WORD_AT(actor);
        if(!guest_writable(entity,0x25cu) || WORD_AT(entity+0x7cu)!=actor || WORD_AT(entity+0x20u)!=8u ||
           (WORD_AT(entity+0x28u)&0x80000000u)) continue;
        /* A copy of the hand record: the launcher reads its mode only. */
        const uint32_t weapon=frame-512u,vectors=frame-128u;
        memcpy((void *)((uintptr_t)weapon+g_xbox_mem_offset),(const void *)((uintptr_t)(actor+0xa4u)+g_xbox_mem_offset),0x130u);
        WORD_AT(weapon+0x30u)=s->mode;
        memcpy((void *)((uintptr_t)vectors+g_xbox_mem_offset),s->vectors,sizeof s->vectors);
        g_esp=frame-768u;story_throw_replaying=1;
        const uint32_t shown=guest_call(sub_001B7680,13,entity,weapon,0u,s->part,vectors,vectors+12u,vectors+24u,vectors+36u,vectors+48u,vectors+60u,2u,actor,s->option);
        /* The original checks the way from the camera to the start once, so a
           charge thrown close to a wall sticks there. View2 keeps that point in
           +40 but sets it to the start itself: the copy began behind the wall. */
        if(s->from_eye && guest_writable(shown,0x22cu))
            memcpy((void *)((uintptr_t)(shown+0x40u)+g_xbox_mem_offset),s->eye,sizeof s->eye);
        story_throw_replaying=0;
        if(getenv("TSFP_STORY_TRACE")) fprintf(stderr,"[PC-STORY-THROW] shown slot=%u mode=%u serial=%u\n",s->slot,s->mode,s->serial);
    }
    restore_registers(&saved);
}
#endif
/*1B7680(entity,weapon,extra,part,six vectors,view,actor,option) launches every
   projectile. View1 is a local player; an NPC throws only on the host. */
void pc_story_network_launch(void (*original)(void))
{
#ifdef _WIN32
    if(!story_throw_replaying && story_shots_scope() && guest_writable(g_esp,56u)) {
        const uint32_t frame=g_esp,entity=WORD_AT(frame+4u),weapon=WORD_AT(frame+8u),actor=WORD_AT(frame+48u),pool=WORD_AT(0x007356d8u);
        const unsigned slot=pool && actor>=pool && !((actor-pool)%0xea0u)?(actor-pool)/0xea0u:UINT32_MAX;
        if(slot<32u && guest_writable(actor,0xea0u) && WORD_AT(actor)==entity && guest_writable(weapon,0x34u) &&
           story_throw_kind(WORD_AT(weapon+0x30u),WORD_AT(frame+16u))) {
            if(!story_shots_owned(slot) && !(slot>=story_npc_humans() && WORD_AT(0x0076b140u)==1u)) {
                g_eax=0;g_esp=frame+4u;return; /* its owner sends this launch */
            }
            StoryThrow s;memset(&s,0,sizeof s);s.magic=STORY_THROW_MAGIC;s.match=story_npc_match();s.slot=slot;
            s.tick=WORD_AT(0x007de318u);s.mode=WORD_AT(weapon+0x30u);s.part=WORD_AT(frame+16u);s.option=WORD_AT(frame+52u);
            int readable=1;
            for(unsigned i=0;i<6u;i++) {
                const uint32_t from=WORD_AT(frame+20u+i*4u);
                if(!guest_writable(from,12u)) {readable=0;break;}
                memcpy(s.vectors+i*3u,(const void *)((uintptr_t)from+g_xbox_mem_offset),12u);
            }
            const uint32_t camera=guest_writable(entity,0x25cu)?WORD_AT(entity+0x150u):0u;
            if(WORD_AT(frame+44u)==1u && guest_writable(camera,0xc0u)) {
                s.from_eye=1u;memcpy(s.eye,(const void *)((uintptr_t)(camera+0xb4u)+g_xbox_mem_offset),sizeof s.eye);
            }
            s.serial=story_throw_sent[slot]+1u;if(!s.serial) s.serial=1u;
            if(readable && story_throw_valid(&s)) {story_throw_sent[slot]=s.serial;story_tank_send(&s,(uint32_t)sizeof s,1u);}
        }
    }
#endif
    original();
}
