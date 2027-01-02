/* Level scripts seat both players in a vehicle(17CF30), for example the tank after
   a cutscene. Only the host runs that action. The guest kept reporting its player
   on foot, so the host dropped it from the seat again. Hand the order to the peer
   that owns the player; its own packets then keep the seat on both sides. */
#ifdef _WIN32
extern void sub_0017CF30(void);
typedef struct StoryBoard {uint32_t magic,match,serial,slot,seat,index,tag,model;} StoryBoard;
#define STORY_BOARD_MAGIC 0x31445253u
static StoryBoard story_board_state[4];
static uint32_t story_board_serial,story_board_tick[4],story_board_applied[4];
static int story_board_replay;
static void story_board_reset(void)
{
    memset(story_board_state,0,sizeof story_board_state);memset(story_board_tick,0,sizeof story_board_tick);
    memset(story_board_applied,0,sizeof story_board_applied);story_board_serial=0;story_board_replay=0;
}
static int story_board_vehicle(uint32_t entity)
{
    return guest_writable(entity,0x2e8u) && WORD_AT(entity+0x20u)==0x400000u && !(WORD_AT(entity+0x28u)&0x80000000u) &&
        guest_writable(WORD_AT(entity+0x7cu),0x168u) && WORD_AT(WORD_AT(entity+0x7cu)+0x140u)<=4u;
}
static uint32_t story_board_find(const StoryBoard *s)
{
    const uint32_t pool=WORD_AT(0x0072f5e8u),count=WORD_AT(0x007b4facu);uint32_t found=0;
    if(!pool || count>16384u || !guest_writable(pool,count*0x2e8u)) return 0;
    for(unsigned i=0;i<count;i++) {
        const uint32_t entity=pool+i*0x2e8u;
        if(WORD_AT(entity+0x20u)!=0x400000u || WORD_AT(entity+0x60u)!=s->tag ||
           (WORD_AT(entity+0x94u)&65535u)!=s->model || !story_board_vehicle(entity)) continue;
        if(i==s->index) return entity;
        if(found) return 0; /* never choose between two alike */
        found=entity;
    }
    return found;
}
static int story_board_receive(uint32_t peer,uint32_t payload,uint32_t type,uint32_t length)
{
    if(type!=0x1eu || !guest_writable(payload,4u) || WORD_AT(payload)!=STORY_BOARD_MAGIC) return 0;
    if(length<sizeof(StoryBoard) || length>sizeof(StoryBoard)+4u || !guest_writable(payload,sizeof(StoryBoard)) ||
       WORD_AT(0x0076b140u)!=2u || !guest_writable(peer,4u) || WORD_AT(peer)!=WORD_AT(0x00774040u)) return 1;
    StoryBoard s;memcpy(&s,(const void *)((uintptr_t)payload+g_xbox_mem_offset),sizeof s);
    if(s.match!=story_npc_match() || !s.serial || !s.slot || s.slot>=4u || s.seat>=4u ||
       (story_board_state[s.slot].serial && (int32_t)(s.serial-story_board_state[s.slot].serial)<=0)) return 1;
    const uint32_t tick=WORD_AT(0x007de318u);
    story_board_state[s.slot]=s;story_board_tick[s.slot]=tick;return 1;
}
static void story_board_frame(void)
{
    const uint32_t tick=WORD_AT(0x007de318u),role=WORD_AT(0x0076b140u);
    for(unsigned slot=1;slot<story_npc_humans() && slot<4u;slot++) {
        const StoryBoard *s=&story_board_state[slot];
        /* An order nobody could follow for ten seconds is stale. */
        if(!s->serial || s->match!=story_npc_match() || story_elapsed(tick,story_board_tick[slot])>600u) continue;
        if(role==1u) {
            if((uint32_t)(tick-story_board_tick[slot])<=240u && !((tick-story_board_tick[slot])%30u)) story_snapshot_send(s,sizeof *s);
            continue;
        }
        const uint32_t context=story_section_context(slot);
        if(role!=2u || !context || story_board_applied[slot]==s->serial || WORD_AT(context+4u)!=0u || WORD_AT(context+0x114u)!=2u) continue;
        const uint32_t body=WORD_AT(context+0x14u),vehicle=story_board_find(s);
        if(!vehicle || s->seat>=WORD_AT(WORD_AT(vehicle+0x7cu)+0x140u)) continue;
        const uint32_t binding=WORD_AT(vehicle+0x7cu)+0x70u+s->seat*0x34u,held=WORD_AT(binding);
        if(held && held!=WORD_AT(body+0x2cu)) continue;
        WORD_AT(binding)=0; /* a mirrored host seat would make17CF30 return early */
        GuestRegisters saved;save_registers(&saved);
        story_board_replay=1;guest_call(sub_0017CF30,3,vehicle,body,s->seat);story_board_replay=0;
        restore_registers(&saved);story_board_applied[slot]=s->serial;
        if(getenv("TSFP_STORY_TRACE")) fprintf(stderr,"[PC-STORY-BOARD] guest slot=%u seat=%u tag=%08X state=%X\n",slot,s->seat,s->tag,WORD_AT(context+0x114u));
    }
}
#endif
void pc_story_network_board(void (*original)(void))
{
#ifdef _WIN32
    const uint32_t vehicle=WORD_AT(g_esp+4u),body=WORD_AT(g_esp+8u),seat=WORD_AT(g_esp+12u);
    original();
    if(story_board_replay || WORD_AT(0x0076b140u)!=1u || !story_progress_session() || seat>=4u ||
       !story_board_vehicle(vehicle) || !guest_writable(body,0x154u)) return;
    const uint32_t context=WORD_AT(body+0x150u),pool=WORD_AT(0x0072f5e8u);
    if(!context || !guest_writable(context,0x1584u) || WORD_AT(context+4u)!=UINT32_MAX) return;
    const unsigned slot=WORD_AT(context);
    if(!slot || slot>=4u || story_section_context(slot)!=context || vehicle<pool ||
       WORD_AT(WORD_AT(vehicle+0x7cu)+0x70u+seat*0x34u)!=WORD_AT(body+0x2cu)) return;
    if(!++story_board_serial) ++story_board_serial;
    story_board_state[slot]=(StoryBoard){STORY_BOARD_MAGIC,story_npc_match(),story_board_serial,slot,seat,
        (vehicle-pool)/0x2e8u,WORD_AT(vehicle+0x60u),WORD_AT(vehicle+0x94u)&65535u};
    story_board_tick[slot]=WORD_AT(0x007de318u);
    story_snapshot_send(&story_board_state[slot],sizeof story_board_state[slot]);
    if(getenv("TSFP_STORY_TRACE")) fprintf(stderr,"[PC-STORY-BOARD] host slot=%u seat=%u tag=%08X\n",slot,seat,WORD_AT(vehicle+0x60u));
#else
    original();
#endif
}
