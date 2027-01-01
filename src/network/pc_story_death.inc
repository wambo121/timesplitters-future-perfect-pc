/* In Story one death ends the mission for everybody: each original death path
   (D3DE0, D3F80, D3FF0, D5580) switches its player off through D3C50 and then the
   partner, and 228940 ends the level once all are off. Online the partner is a
   replica. Its next packet (35D480) switched it on again before that check, so a
   dead host stayed there without Game Over; a guest's death never reached the
   host at all. Each peer now remembers its own player's death and the host ends
   the mission by the same original call. */
#ifdef _WIN32
extern void sub_00067450(void);
typedef struct StoryDeath {uint32_t magic,match;} StoryDeath;
#define STORY_DEATH_MAGIC 0x31485444u
static int story_death_seen;
static uint32_t story_death_tick,story_death_slot;
static void story_death_reset(void) {story_death_seen=0;story_death_tick=story_death_slot=0;}
static void story_death_note(uint32_t context)
{
    if(!guest_writable(context,0x1584u) || WORD_AT(context+4u)>=4u || WORD_AT(0x007de30cu)!=7u ||
       story_death_seen || !story_progress_session()) return;
    story_death_seen=1;story_death_tick=WORD_AT(0x007de318u);story_death_slot=WORD_AT(context);
}
/* The match value includes the reload epoch: a late report cannot end a retry. */
static int story_death_receive(uint32_t peer,uint32_t payload,uint32_t type,uint32_t length)
{
    if(type!=0x1eu || !guest_writable(payload,4u) || WORD_AT(payload)!=STORY_DEATH_MAGIC) return 0;
    if(length<sizeof(StoryDeath) || length>sizeof(StoryDeath)+4u || !guest_writable(payload,sizeof(StoryDeath)) ||
       !guest_writable(peer,0x40u) || !story_progress_session() || WORD_AT(0x0076b140u)!=1u ||
       WORD_AT(payload+4u)!=story_npc_match() || WORD_AT(0x007de30cu)!=7u) return 1;
    const unsigned slot=story_peer_slot(peer);
    if(slot<4u && !story_shots_owned(slot) && !story_death_seen) {
        story_death_seen=1;story_death_tick=WORD_AT(0x007de318u);story_death_slot=slot;
    }
    return 1;
}
static void story_death_frame(void)
{
    if(!story_death_seen || !story_progress_session() || WORD_AT(0x007de30cu)!=7u) return;
    const uint32_t tick=WORD_AT(0x007de318u);
    if(WORD_AT(0x0076b140u)==2u) {
        if(tick-story_death_tick<2u || (tick-story_death_tick-2u)%30u) return;
        const StoryDeath d={STORY_DEATH_MAGIC,story_npc_match()};
        story_snapshot_send(&d,sizeof d);return;
    }
    /* The original gets its own check first; success and scenes keep priority. */
    if(WORD_AT(0x0076b140u)!=1u || tick==story_death_tick || (WORD_AT(0x007de45cu)&0x02008000u) ||
       (WORD_AT(0x007de458u)&0x20000200u)) return;
    fprintf(stderr,"[PC-STORY-DEATH] host ends mission for slot=%u tick=%u\n",story_death_slot,tick);
    story_death_seen=0;WORD_AT(0x007de45cu)|=0x00010000u;
    GuestRegisters saved;save_registers(&saved);
    guest_call(sub_00067450,1,0u);
    restore_registers(&saved);
}
#endif
