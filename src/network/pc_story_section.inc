/* A mission keeps one level section loaded. Local co-op moves the partner along
   when either player enters another one, in the same update. Online each peer
   evaluated that with its own stale view of the other player: the partner's old
   position switched the section back and moved the first player instead.
   The host now decides; each peer moves only the player it owns. */
#ifdef _WIN32
extern void sub_000618C0(void),sub_00061E90(void),sub_0009A510(void),sub_0023EF90(void);
extern void sub_0025C440(void),sub_0025C5C0(void);
typedef struct StorySection {uint32_t magic,match,serial,section,move_mask,node;} StorySection;
#define STORY_SECTION_MAGIC 0x31434553u
static StorySection story_section_state;
static uint32_t story_section_serial,story_section_moved,story_section_tick,story_section_applied,story_section_differs;
static uint32_t story_section_wait[4]; /* 0 settled, otherwise tick of the move */
static uint32_t story_section_arrived[4]; /* waiting player: seen there without a break since */
static int story_section_sent;
static void story_section_reset(void)
{
    memset(&story_section_state,0,sizeof story_section_state);memset(story_section_wait,0,sizeof story_section_wait);
    memset(story_section_arrived,0,sizeof story_section_arrived);
    story_section_serial=story_section_moved=story_section_tick=story_section_applied=story_section_differs=0;story_section_sent=0;
}
static uint32_t story_section_context(unsigned slot)
{
    const uint32_t contexts=WORD_AT(0x007b0c48u);
    if(!contexts || slot>=story_npc_humans() || !guest_writable(contexts+slot*0x1584u,0x1584u)) return 0;
    const uint32_t context=contexts+slot*0x1584u,entity=WORD_AT(context+0x14u);
    if(WORD_AT(context)!=slot || story_departed_context(context) || !guest_writable(entity,0x154u) ||
       WORD_AT(entity+0x150u)!=context || !guest_writable(WORD_AT(entity+0x7cu),0xea0u)) return 0;
    return context;
}
/* Same test as 61EE0: no navigation node or no pack for the room means none. */
static uint32_t story_section_of(unsigned slot)
{
    const uint32_t context=story_section_context(slot);
    if(!context || WORD_AT(WORD_AT(WORD_AT(context+0x14u)+0x7cu)+0x678u)==UINT32_MAX) return UINT32_MAX;
    GuestRegisters saved;save_registers(&saved);
    g_ecx=WORD_AT(context+0x1568u);
    const uint32_t section=guest_call(sub_000618C0,0);
    restore_registers(&saved);return section;
}
static int story_section_load(uint32_t section)
{
    GuestRegisters saved;save_registers(&saved);
    const uint32_t changed=guest_call(sub_00061E90,2,section,0u);
    restore_registers(&saved);return changed==1u;
}
/* The original partner warp: a standing pad near the leading player's node. */
static uint32_t story_section_node(unsigned slot)
{
    const uint32_t actor=WORD_AT(WORD_AT(story_section_context(slot)+0x14u)+0x7cu);
    GuestRegisters saved;save_registers(&saved);
    const uint32_t pad=guest_call(sub_0025C5C0,1,WORD_AT(0x00715f2cu)+WORD_AT(actor+0x678u)*32u);
    const uint32_t node=guest_call(sub_0009A510,1,pad);
    restore_registers(&saved);return node;
}
/* Mission6's mine cart owns its rider until the ride ends(212060). 25C440 puts
   the player on foot but leaves actor+C04 on the cart, and the next walking step
   (D9230) faults on the missing floor. */
static int story_section_rides(unsigned slot)
{
    const uint32_t context=story_section_context(slot);
    return context && WORD_AT(context+0x114u)==0x4000u;
}
static void story_section_move(unsigned slot,uint32_t node)
{
    if(node>65535u || story_section_rides(slot)) return;
    GuestRegisters saved;save_registers(&saved);
    guest_call(sub_0025C440,5,slot,node,2u,1u,1u);
    restore_registers(&saved);
}
static int story_section_receive(uint32_t peer,uint32_t payload,uint32_t type,uint32_t length)
{
    if(type!=0x1eu || !guest_writable(payload,4u) || WORD_AT(payload)!=STORY_SECTION_MAGIC) return 0;
    if(length<sizeof(StorySection) || length>sizeof(StorySection)+4u || !guest_writable(payload,sizeof(StorySection)) ||
       WORD_AT(0x0076b140u)!=2u || !guest_writable(peer,4u) || WORD_AT(peer)!=WORD_AT(0x00774040u)) return 1;
    StorySection s;memcpy(&s,(const void *)((uintptr_t)payload+g_xbox_mem_offset),sizeof s);
    if(s.match!=story_npc_match() || !s.serial || s.section==UINT32_MAX || s.move_mask>15u ||
       (story_section_state.serial && (int32_t)(s.serial-story_section_state.serial)<0)) return 1;
    story_section_state=s;return 1;
}
static void story_section_publish(uint32_t section,uint32_t mask,uint32_t node)
{
    if(!++story_section_serial) ++story_section_serial;
    story_section_state=(StorySection){STORY_SECTION_MAGIC,story_npc_match(),story_section_serial,section,mask,node};
    story_section_sent=0;
}
static void story_section_settle(void)
{
    const uint32_t tick=WORD_AT(0x007de318u);
    for(unsigned slot=1;slot<4u;slot++) {story_section_wait[slot]=tick?tick:1u;story_section_arrived[slot]=0;}
}
static void story_section_host(void)
{
    const uint32_t tick=WORD_AT(0x007de318u);const unsigned humans=story_npc_humans();
    uint32_t current=WORD_AT(0x007de314u),sections[4],riders=0;
    for(unsigned slot=0;slot<humans;slot++) if(story_section_rides(slot)) {
        riders|=1u<<slot;story_section_wait[slot]=story_section_arrived[slot]=0;
    }
    /* A script or cutscene moved everybody: peers have yet to report from there. */
    if(story_section_state.serial && story_section_state.section!=current) story_section_settle();
    for(unsigned slot=0;slot<humans;slot++) {
        sections[slot]=story_section_of(slot);
        if(sections[slot]!=current) {story_section_arrived[slot]=0;continue;}
        if(!story_section_wait[slot]) continue;
        /* The host's local warp shows a guest there at once. Packets it sent
           before moving then return it to the old section for a round trip, and
           following those would drag the leading player back. */
        if(!story_section_arrived[slot]) story_section_arrived[slot]=tick?tick:1u;
        if(!slot || (uint32_t)(tick-story_section_arrived[slot])>=60u) story_section_wait[slot]=story_section_arrived[slot]=0;
    }
    for(unsigned slot=0;slot<humans;slot++) {
        if(story_section_wait[slot] || sections[slot]==UINT32_MAX || sections[slot]==current) continue;
        /* The cart cannot turn back: a partner elsewhere is fetched, not followed. */
        if(riders && !(riders&(1u<<slot))) {story_section_wait[slot]=tick?tick:1u;story_section_arrived[slot]=0;continue;}
        const uint32_t next=sections[slot];
        if(!story_section_load(next)) break;
        GuestRegisters saved;save_registers(&saved);
        const int cutscene=guest_call(sub_0023EF90,1,WORD_AT(0x007de310u))!=0u;
        restore_registers(&saved);
        /* Cutscene packs place both players themselves. */
        uint32_t mask=0;
        for(unsigned other=0;other<humans;other++) if(other!=slot && !(riders&(1u<<other)) && sections[other]!=next && story_section_context(other)) {
            story_section_wait[other]=tick?tick:1u;story_section_arrived[other]=0;
            if(!cutscene) mask|=1u<<other;
        }
        const uint32_t node=story_section_node(slot);
        story_section_publish(next,mask,node);current=next;
        if(mask&1u) story_section_move(0,node);
        if(getenv("TSFP_STORY_TRACE")) fprintf(stderr,"[PC-STORY-SECTION] host section=%08X leader=%u move=%u node=%u\n",next,slot,mask,node);
        break;
    }
    /* A moved player still reported elsewhere after two seconds never arrived. */
    uint32_t late=0;unsigned leader=humans;
    for(unsigned slot=0;slot<humans;slot++) {
        if(sections[slot]==current) {if(leader==humans) leader=slot;}
        else if(story_section_wait[slot] && sections[slot]!=UINT32_MAX && (uint32_t)(tick-story_section_wait[slot])>=120u) late|=1u<<slot;
    }
    if(late && leader<humans) {
        const uint32_t node=story_section_node(leader);
        for(unsigned slot=0;slot<humans;slot++) if(late&(1u<<slot)) story_section_wait[slot]=tick?tick:1u;
        story_section_publish(current,late,node);
        if(late&1u) story_section_move(0,node);
    }
    if(!story_section_state.serial) story_section_publish(current,0,0);
    else if(story_section_state.section!=current) story_section_publish(current,0,0);
    if(current!=UINT32_MAX && (!story_section_sent || (uint32_t)(tick-story_section_tick)>=60u)) {
        story_snapshot_send(&story_section_state,sizeof story_section_state);
        story_section_sent=1;story_section_tick=tick;
    }
}
static void story_section_guest(void)
{
    const StorySection s=story_section_state;
    if(!s.serial || s.match!=story_npc_match()) return;
    if(WORD_AT(0x007de314u)==s.section) {story_section_applied=s.serial;story_section_differs=0;}
    else {
        /* This peer's own script may be ahead of the host for a moment. */
        if(story_section_applied==s.serial && ++story_section_differs<120u) return;
        if(!story_section_load(s.section)) return;
        story_section_applied=s.serial;story_section_differs=0;
    }
    if(story_section_moved==s.serial) return;
    story_section_moved=s.serial;
    for(unsigned slot=1;slot<story_npc_humans();slot++) {
        const uint32_t context=story_section_context(slot);
        if((s.move_mask&(1u<<slot)) && context && WORD_AT(context+4u)==0u && story_section_of(slot)!=s.section) {
            story_section_move(slot,s.node);
            if(getenv("TSFP_STORY_TRACE")) fprintf(stderr,"[PC-STORY-SECTION] guest moved section=%08X node=%u\n",s.section,s.node);
        }
    }
}
#endif
void pc_story_network_section(void (*original)(void))
{
#ifdef _WIN32
    if(story_progress_session()) {
        /* Scripted cutscenes hold the section exactly as the original does. */
        if(WORD_AT(0x007de458u)&0x20000200u) {
            if(WORD_AT(0x0076b140u)==1u) story_section_settle();
        } else {
            if(WORD_AT(0x0076b140u)==1u) story_section_host();
            else if(WORD_AT(0x0076b140u)==2u) story_section_guest();
            story_board_frame();
        }
        g_esp+=4u;return;
    }
#endif
    original();
}
/* 238100 asks for a cutscene's section and sets flag200 even when 61E90 refused
   because another section was still loading. It asks again every tick, but flag200
   then refuses each request and the scene never starts. Solo play loads the first
   section before the first tick; online the players stand there only afterwards. */
void pc_story_network_section_load(void (*original)(void))
{
#ifdef _WIN32
    const uint32_t flags=WORD_AT(0x007de458u);
    if((flags&0x200u) && WORD_AT(g_esp)==0x00238105u && WORD_AT(0x0078cd58u)==UINT32_MAX &&
       WORD_AT(0x006d7840u)==0x10u && WORD_AT(g_esp+4u)!=WORD_AT(0x007de314u) && story_progress_session()) {
        const uint32_t section=WORD_AT(g_esp+4u);
        WORD_AT(0x007de458u)=flags&~0x200u;
        original();
        WORD_AT(0x007de458u)|=0x200u;
        if(getenv("TSFP_STORY_TRACE")) fprintf(stderr,"[PC-STORY-SECTION] role=%u cutscene section=%08X loaded late\n",WORD_AT(0x0076b140u),section);
        return;
    }
#endif
    original();
}
