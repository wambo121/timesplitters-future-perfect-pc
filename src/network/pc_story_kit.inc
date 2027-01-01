/* A player who drops out and returns gets back what they carried themselves,
 * not a copy of the host's inventory. Guests report their weapons and total
 * rounds; the host keeps the last report per player, including the state at
 * the newest checkpoint, so even a crashed guest process can be restored.
 * Reports and restores share one numeric record and carry no pointers. */
#ifdef _WIN32
enum {STORY_KIT_KINDS=46,STORY_KIT_PLAYERS=8,STORY_KIT_NAME=32};
#define STORY_KIT_MAGIC 0x3154494bu
typedef struct StoryKit {
    uint32_t magic,match,serial,applied,slot,selected,owned[3];int16_t rounds[STORY_KIT_KINDS];
} StoryKit;
_Static_assert(sizeof(StoryKit)==128,"Story kit wire layout");
typedef struct StoryKitPlayer {
    uint8_t name[STORY_KIT_NAME];uint32_t slot,used;int live,saved;StoryKit now,checkpoint;
} StoryKitPlayer;
static StoryKitPlayer story_kit_players[STORY_KIT_PLAYERS];
static StoryKit story_kit_restore[4]; /* host: unanswered restore per slot */
static uint32_t story_kit_tick,story_kit_serial,story_kit_clock;
static int story_kit_sent;
static unsigned story_kit_rejoined_slots; /* returned since the newest checkpoint */
static StoryKit story_kit_pending,story_kit_reported; /* guest */
static uint32_t story_kit_applied;

static void story_kit_reset(void)
{
    memset(story_kit_players,0,sizeof story_kit_players);memset(story_kit_restore,0,sizeof story_kit_restore);
    memset(&story_kit_pending,0,sizeof story_kit_pending);memset(&story_kit_reported,0,sizeof story_kit_reported);
    story_kit_applied=story_kit_rejoined_slots=0;story_kit_sent=0;
}
static void story_kit_checkpoint(void)
{
    for(unsigned i=0;i<STORY_KIT_PLAYERS;i++) if(story_kit_players[i].live) {
        story_kit_players[i].checkpoint=story_kit_players[i].now;story_kit_players[i].saved=1;
    }
    story_kit_rejoined_slots=0;
}
static const uint8_t *story_kit_name(unsigned slot)
{ return (const uint8_t *)((uintptr_t)(0x00777248u+slot*0x124u)+g_xbox_mem_offset); }
static StoryKitPlayer *story_kit_find(unsigned slot,int exact)
{
    StoryKitPlayer *other=NULL;
    for(unsigned i=0;i<STORY_KIT_PLAYERS;i++) {
        StoryKitPlayer *p=&story_kit_players[i];
        if(!p->live || memcmp(p->name,story_kit_name(slot),STORY_KIT_NAME)) continue;
        if(p->slot==slot) return p;
        /* The same player may return into another free slot. */
        if(p->name[0] && (!other || p->used>other->used)) other=p;
    }
    return exact?NULL:other;
}
static void story_kit_queue(unsigned slot,const StoryKit *kit)
{
    if(!++story_kit_serial) ++story_kit_serial;
    story_kit_restore[slot]=*kit;story_kit_restore[slot].serial=story_kit_serial;
    story_kit_restore[slot].slot=slot;story_kit_sent=0;
}
/* Returns whether this player had an inventory of their own to restore. */
static int story_kit_rejoined(unsigned slot)
{
    if(!slot || slot>=4u) return 0;
    memset(&story_kit_restore[slot],0,sizeof story_kit_restore[slot]);
    story_kit_rejoined_slots|=1u<<slot;
    const StoryKitPlayer *p=story_kit_find(slot,0);
    if(!p) return 0;
    story_kit_queue(slot,&p->now);
    fprintf(stderr,"[PC-STORY-KIT] restore slot=%u weapon=%u owned=%08X\n",slot,p->now.selected,p->now.owned[0]);
    return 1;
}
/* Host reload. Everyone returns to the checkpoint. The bookmark of a player
   who came back after it was captured empty-handed, so send theirs again. */
static void story_kit_reload(uint32_t checkpoint)
{
    if(!checkpoint) {story_kit_reset();return;}
    memset(story_kit_restore,0,sizeof story_kit_restore);
    for(unsigned i=0;i<STORY_KIT_PLAYERS;i++) if(story_kit_players[i].saved)
        story_kit_players[i].now=story_kit_players[i].checkpoint;
    for(unsigned slot=1;slot<4u;slot++) if(story_kit_rejoined_slots&(1u<<slot)) {
        const StoryKitPlayer *p=story_kit_find(slot,0);
        if(p) story_kit_queue(slot,&p->now);
    }
}
static int story_kit_valid(const StoryKit *k)
{
    if(k->magic!=STORY_KIT_MAGIC || k->match!=story_npc_match() || !k->slot || k->slot>=story_npc_humans() ||
       k->selected>=70u || (k->owned[2]&~0x3fu)) return 0;
    for(unsigned i=0;i<STORY_KIT_KINDS;i++) if(k->rounds[i]<0) return 0;
    return 1;
}
static void story_kit_send(const StoryKit *kit)
{
    const uint32_t frame=g_esp,node=WORD_AT(0x00774028u),buffer=frame-512u;
    if(frame<2048u || !guest_writable(frame-2048u,2048u) || !guest_writable(node,0x35u)) return;
    WORD_AT(buffer)=0;memcpy((void *)((uintptr_t)(buffer+4u)+g_xbox_mem_offset),kit,sizeof *kit);
    GuestRegisters saved;save_registers(&saved);g_esp=frame-1024u;
    guest_call(sub_00353A90,5,node,0x1eu,buffer,(uint32_t)sizeof *kit+4u,1u);
    restore_registers(&saved);
}
static int32_t story_kit_loaded(uint32_t actor,unsigned kind)
{
    GuestRegisters saved;save_registers(&saved);
    const int32_t loaded=(int32_t)guest_call(sub_001B67E0,2,actor,kind);
    restore_registers(&saved);return loaded;
}
static int32_t story_kit_reserve(uint32_t actor,unsigned kind)
{ int16_t v;memcpy(&v,(const void *)((uintptr_t)(actor+0x61eu+kind*2u)+g_xbox_mem_offset),2u);return v; }
static int story_kit_owns(uint32_t actor,unsigned weapon)
{ return *(const uint8_t *)((uintptr_t)(actor+0x54cu+weapon)+g_xbox_mem_offset)!=0; }
static void story_kit_read(uint32_t actor,StoryKit *kit)
{
    for(unsigned weapon=0;weapon<70u;weapon++)
        if(story_kit_owns(actor,weapon)) kit->owned[weapon/32u]|=1u<<(weapon&31u);
    kit->selected=WORD_AT(actor+0x94u);
    for(unsigned kind=1;kind<45u;kind++) {
        const int32_t rounds=story_kit_reserve(actor,kind)+story_kit_loaded(actor,kind);
        kit->rounds[kind]=(int16_t)(rounds<0?0:rounds>32767?32767:rounds);
    }
}
static void story_kit_apply(uint32_t actor,const StoryKit *kit)
{
    GuestRegisters saved;save_registers(&saved);
    /* Rounds first: the original grant fills the new weapon's clip from them. */
    for(unsigned kind=1;kind<45u;kind++) {
        const int32_t missing=kit->rounds[kind]-story_kit_reserve(actor,kind)-story_kit_loaded(actor,kind);
        if(missing>0) guest_call(sub_001BA220,3,actor,kind,(uint32_t)missing);
    }
    for(unsigned weapon=2;weapon<70u;weapon++)
        if((kit->owned[weapon/32u]&(1u<<(weapon&31u))) && !story_kit_owns(actor,weapon))
            guest_call(sub_001BFCA0,2,actor,weapon);
    for(unsigned kind=1;kind<45u;kind++) {
        int32_t reserve=kit->rounds[kind]-story_kit_loaded(actor,kind);
        if(reserve<0) reserve=0;
        if(reserve<story_kit_reserve(actor,kind)) {
            const int16_t value=(int16_t)reserve;
            memcpy((void *)((uintptr_t)(actor+0x61eu+kind*2u)+g_xbox_mem_offset),&value,2u);
        }
    }
    if(kit->selected && story_kit_owns(actor,kit->selected)) guest_call(sub_001BA130,2,actor,kit->selected);
    restore_registers(&saved);
}
static int story_kit_receive(uint32_t peer,uint32_t payload,uint32_t type,uint32_t length)
{
    if(type!=0x1eu || length<sizeof(StoryKit) || length>sizeof(StoryKit)+4u ||
       !guest_writable(payload,sizeof(StoryKit)) || WORD_AT(payload)!=STORY_KIT_MAGIC) return 0;
    StoryKit kit;memcpy(&kit,(const void *)((uintptr_t)payload+g_xbox_mem_offset),sizeof kit);
    if(!story_loadout_session() || !guest_writable(peer,4u) || !story_kit_valid(&kit)) return 1;
    if(WORD_AT(0x0076b140u)==2u) {
        if(WORD_AT(peer)==WORD_AT(0x00774040u) && kit.serial && kit.serial!=story_kit_applied) story_kit_pending=kit;
        return 1;
    }
    if(WORD_AT(0x0076b140u)!=1u || story_peer_slot(peer)!=kit.slot) return 1;
    /* Until the restore arrived, a report only shows the empty hands. */
    if(story_kit_restore[kit.slot].serial) {
        if(kit.applied!=story_kit_restore[kit.slot].serial) return 1;
        memset(&story_kit_restore[kit.slot],0,sizeof story_kit_restore[kit.slot]);
    }
    StoryKitPlayer *p=story_kit_find(kit.slot,1);
    if(!p) {
        p=&story_kit_players[0];
        for(unsigned i=1;i<STORY_KIT_PLAYERS;i++) if(story_kit_players[i].used<p->used) p=&story_kit_players[i];
        memset(p,0,sizeof *p);memcpy(p->name,story_kit_name(kit.slot),sizeof p->name);p->slot=kit.slot;
    }
    p->now=kit;p->live=1;p->used=++story_kit_clock;
    return 1;
}
static void story_kit_frame(void)
{
    if(!story_loadout_session()) return;
    const uint32_t tick=WORD_AT(0x007de318u);
    if(WORD_AT(0x0076b140u)==1u) {
        if(story_kit_sent && (uint32_t)(tick-story_kit_tick)<60u) return;
        for(unsigned slot=1;slot<story_npc_humans() && slot<4u;slot++) if(story_kit_restore[slot].serial) {
            story_kit_restore[slot].match=story_npc_match();
            story_kit_send(&story_kit_restore[slot]);story_kit_sent=1;story_kit_tick=tick;
        }
        return;
    }
    if(WORD_AT(0x0076b140u)!=2u || story_rejoin_pending || story_context_start_pending ||
       story_checkpoint_restore_pending || WORD_AT(0x007de30cu)!=7u) return;
    const uint32_t contexts=WORD_AT(0x007b0c48u),pool=WORD_AT(0x007356d8u);
    if(!contexts || !pool) return;
    for(unsigned slot=1;slot<story_npc_humans() && slot<4u;slot++) {
        const uint32_t context=contexts+slot*0x1584u,actor=pool+slot*0xea0u;
        if(!guest_writable(context,0x1584u) || !guest_writable(actor,0xea0u) || WORD_AT(context)!=slot ||
           WORD_AT(context+4u)>=4u || WORD_AT(context+0x114u)!=2u) continue;
        const uint32_t entity=WORD_AT(actor);
        if(!guest_writable(entity,0x25cu) || WORD_AT(entity+0x7cu)!=actor || WORD_AT(entity+0x150u)!=context) continue;
        if(story_kit_pending.serial && story_kit_pending.slot==slot && story_kit_pending.match==story_npc_match()) {
            story_kit_apply(actor,&story_kit_pending);
            story_kit_applied=story_kit_pending.serial;story_kit_pending.serial=0;story_kit_sent=0;
            fprintf(stderr,"[PC-STORY-KIT] own inventory restored slot=%u weapon=%u\n",slot,WORD_AT(actor+0x94u));
        }
        if(story_kit_sent && (uint32_t)(tick-story_kit_tick)<30u) return;
        StoryKit kit;memset(&kit,0,sizeof kit);
        kit.magic=STORY_KIT_MAGIC;kit.match=story_npc_match();kit.applied=story_kit_applied;kit.slot=slot;
        story_kit_read(actor,&kit);
        if(kit.selected<70u && memcmp(&kit,&story_kit_reported,sizeof kit)) {story_kit_send(&kit);story_kit_reported=kit;}
        story_kit_sent=1;story_kit_tick=tick;return;
    }
}
#endif
