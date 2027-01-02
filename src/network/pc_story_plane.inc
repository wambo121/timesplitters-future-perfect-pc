/* Scotland's background planes: 2311F0 launches one (230F80) five seconds after
   the last has gone and rolls its route and model on each peer's own random
   stream, so both players saw a different plane somewhere else. The host's
   launch decides. Its random state travels to the guests, whose own launch
   waits for it and then repeats exactly the same rolls. */
#ifdef _WIN32
#define STORY_PLANE_MAGIC 0x31454e50u
#define STORY_PLANE_TIMER WORD_AT(0x0075c970u)
#define STORY_PLANE_SPECIAL WORD_AT(0x0075c97cu) /* the one rare model has been shown */
enum {STORY_PLANE_STALE=300u,STORY_PLANE_NOW=0x100000u};
typedef struct StoryPlane {uint32_t magic,match,serial,random[2],special;} StoryPlane;
static StoryPlane story_plane_pending;
static uint32_t story_plane_serial,story_plane_done,story_plane_tick;
static void story_plane_reset(void)
{
    memset(&story_plane_pending,0,sizeof story_plane_pending);
    story_plane_serial=story_plane_done=story_plane_tick=0;
}
static int story_plane_receive(uint32_t peer,uint32_t payload,uint32_t type,uint32_t length)
{
    if(type!=0x1eu || !guest_writable(payload,4u) || WORD_AT(payload)!=STORY_PLANE_MAGIC) return 0;
    if(!story_world_session() || WORD_AT(0x0076b140u)!=2u || !guest_writable(peer,4u) ||
       WORD_AT(peer)!=WORD_AT(0x00774040u) || length<sizeof(StoryPlane) || length>sizeof(StoryPlane)+4u ||
       !guest_writable(payload,sizeof(StoryPlane))) return 1;
    StoryPlane s;memcpy(&s,(const void *)((uintptr_t)payload+g_xbox_mem_offset),sizeof s);
    if(s.match!=story_npc_match() || !s.serial || s.special>1u || s.serial==story_plane_done) return 1;
    story_plane_pending=s;story_plane_tick=WORD_AT(0x007de318u);
    STORY_PLANE_TIMER=STORY_PLANE_NOW; /* launch at the original's next look */
    return 1;
}
#endif
void pc_story_network_plane_launch(void (*original)(void))
{
#ifdef _WIN32
    if(story_world_session() && WORD_AT(0x0076b140u)==1u) {
        StoryPlane s={STORY_PLANE_MAGIC,story_npc_match(),story_plane_serial+1u,{WORD_AT(0x004e7950u),WORD_AT(0x004e7954u)},0u};
        const uint32_t shown=STORY_PLANE_SPECIAL;
        if(!s.serial) s.serial=1u;
        original();
        s.special=!shown && STORY_PLANE_SPECIAL;
        story_plane_serial=s.serial;story_tank_send(&s,(uint32_t)sizeof s,1u);
        return;
    }
    if(story_world_session() && WORD_AT(0x0076b140u)==2u) {
        const StoryPlane s=story_plane_pending;
        if(!s.serial || s.match!=story_npc_match() || story_elapsed(WORD_AT(0x007de318u),story_plane_tick)>STORY_PLANE_STALE) {
            story_plane_pending.serial=0;g_esp+=4u;return;
        }
        const uint32_t random[2]={WORD_AT(0x004e7950u),WORD_AT(0x004e7954u)};
        story_plane_pending.serial=0;story_plane_done=s.serial;
        WORD_AT(0x004e7950u)=s.random[0];WORD_AT(0x004e7954u)=s.random[1];STORY_PLANE_SPECIAL=!s.special;
        original();
        WORD_AT(0x004e7950u)=random[0];WORD_AT(0x004e7954u)=random[1];STORY_PLANE_SPECIAL=s.special;
        return;
    }
#endif
    original();
}
