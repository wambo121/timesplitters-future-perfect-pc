/* Story speech belongs to the host script. Sound handles, subtitle data and
   lip-sync tracks are created locally through the original speech API. */
#ifdef _WIN32
extern void sub_00164C40(void),sub_001CB260(void),sub_00164310(void);
typedef struct StoryDialogue {
    uint32_t magic,match,serial,slot,spawn,line,flags;
} StoryDialogue;
#define STORY_DIALOGUE_MAGIC 0x314C4453u
static StoryDialogue story_dialogue_pending[64];
static uint32_t story_dialogue_arrived[64];
static uint32_t story_dialogue_serial,story_dialogue_seen[256],story_dialogue_high;
static unsigned story_dialogue_read,story_dialogue_count;
static int story_dialogue_replay;
/* A guest's level script speaks the same line by itself, a few ticks before or
   after the host's copy arrives. Pair the two so that it is heard once. */
#define STORY_DIALOGUE_RADIO 32u /* slot of lines without a visible speaker */
#define STORY_DIALOGUE_PAIR 600u
typedef struct StoryDialogueHeard {uint32_t slot,line,tick;int local,open;} StoryDialogueHeard;
static StoryDialogueHeard story_dialogue_heard[32];
static unsigned story_dialogue_heard_next;
/* The newest line of each slot and the body that began it. */
typedef struct StoryDialogueSpoken {StoryDialogue line;uint32_t entity,tick;} StoryDialogueSpoken;
static StoryDialogueSpoken story_dialogue_spoken[32];
static int story_dialogue_paired(uint32_t slot,uint32_t line,int local)
{
    const uint32_t tick=WORD_AT(0x007de318u);
    for(unsigned i=0;i<32u;i++) {
        StoryDialogueHeard *h=&story_dialogue_heard[i];
        if(h->open && h->local!=local && h->slot==slot && h->line==line && story_elapsed(tick,h->tick)<STORY_DIALOGUE_PAIR) {h->open=0;return 1+(int)story_elapsed(tick,h->tick);}
    }
    story_dialogue_heard[story_dialogue_heard_next++%32u]=(StoryDialogueHeard){slot,line,tick,local,1};
    return 0;
}
/* The script waits for its voice: give it the one that is already running. */
static int story_dialogue_adopt(uint32_t script,uint32_t voice,uint32_t entity,int age)
{
    if(!script) return 1;
    if((int32_t)voice<0 && age<=60) return 0; /* cut off, not spoken to its end */
    if(!guest_writable(script,0x48u) || !guest_writable(WORD_AT(script),0xc0u) || WORD_AT(WORD_AT(script)+0x38u)) return 0;
    WORD_AT(script+0x20u)=voice;if(entity) WORD_AT(script+0x24u)=WORD_AT(entity+0x2cu);
    return 1;
}
static void story_dialogue_reset(void)
{
    story_dialogue_serial=story_dialogue_high=0;story_dialogue_read=story_dialogue_count=0;
    memset(story_dialogue_seen,0,sizeof story_dialogue_seen);story_dialogue_replay=0;
    memset(story_dialogue_spoken,0,sizeof story_dialogue_spoken);
    memset(story_dialogue_heard,0,sizeof story_dialogue_heard);story_dialogue_heard_next=0;
}
static int story_dialogue_session(void)
{return story_npc_session() && story_campaign_gameplay();}
static int story_dialogue_receive(uint32_t peer,uint32_t payload,uint32_t type,uint32_t length)
{
    if(type!=0x1eu || !guest_writable(payload,4u) || WORD_AT(payload)!=STORY_DIALOGUE_MAGIC) return 0;
    if(length<sizeof(StoryDialogue) || length>sizeof(StoryDialogue)+4u ||
       !guest_writable(payload,sizeof(StoryDialogue)) || WORD_AT(0x0076b140u)!=2u ||
       !story_dialogue_session() || !guest_writable(peer,4u) || WORD_AT(peer)!=WORD_AT(0x00774040u)) return 1;
    StoryDialogue s;memcpy(&s,(const void *)((uintptr_t)payload+g_xbox_mem_offset),sizeof s);
    if(s.match!=story_npc_match() || !s.serial || s.slot>STORY_DIALOGUE_RADIO || !s.line || s.line>0x1ffffu ||
       (s.flags&~(s.slot==STORY_DIALOGUE_RADIO?0x4001ffffu:0x1ffffu)) || (int32_t)(story_dialogue_high-s.serial)>=256 ||
       story_dialogue_seen[s.serial%256u]==s.serial || story_dialogue_count>=64u) return 1;
    story_dialogue_seen[s.serial%256u]=s.serial;
    if((int32_t)(s.serial-story_dialogue_high)>0) story_dialogue_high=s.serial;
    const unsigned index=(story_dialogue_read+story_dialogue_count++)%64u;
    story_dialogue_pending[index]=s;story_dialogue_arrived[index]=WORD_AT(0x007de318u);
    return 1;
}
static void story_dialogue_frame(void)
{
    if(!story_dialogue_session() || WORD_AT(0x0076b140u)!=2u || WORD_AT(0x007de30cu)!=7u) return;
    const uint32_t pool=WORD_AT(0x007356d8u);
    if(!pool || !guest_writable(pool,32u*0xea0u)) return;
    GuestRegisters saved;save_registers(&saved);
    while(story_dialogue_count) {
        const StoryDialogue s=story_dialogue_pending[story_dialogue_read];
        if(s.slot==STORY_DIALOGUE_RADIO) {
            if(s.match==story_npc_match() && !story_dialogue_paired(s.slot,s.line,0)) {
                story_dialogue_replay=1;guest_call(sub_00164310,3,s.line,s.flags,0u);story_dialogue_replay=0;
            }
            story_dialogue_read=(story_dialogue_read+1u)%64u;--story_dialogue_count;continue;
        }
        const uint32_t actor=pool+s.slot*0xea0u,entity=WORD_AT(actor);
        /* A reliable dialogue may overtake its unreliable creation snapshot.
           Wait for this generation; an obsolete line must never attach to a
           replacement actor. Newer host snapshots make it safe to discard. */
        const int ready=guest_writable(entity,0x25cu) && WORD_AT(entity+0x7cu)==actor && WORD_AT(entity+0x258u)==s.spawn;
        if(!ready && s.match==story_npc_match() &&
           story_elapsed(WORD_AT(0x007de318u),story_dialogue_arrived[story_dialogue_read])<300u) break;
        if(ready && s.match==story_npc_match() && !story_dialogue_paired(s.slot,s.line,0)) {
            story_dialogue_replay=1;
            guest_call(sub_00164C40,4,actor,s.line,s.flags,0u);
            story_dialogue_replay=0;
            story_dialogue_spoken[s.slot]=(StoryDialogueSpoken){s,WORD_AT(entity+0x2cu),WORD_AT(0x007de318u)};
        }
        story_dialogue_read=(story_dialogue_read+1u)%64u;--story_dialogue_count;
    }
    /* The guest's own mission script may replace a body the host's snapshot had
       just created. Removing the first one stops its voice: say the line again. */
    for(unsigned slot=story_npc_humans();slot<32u;slot++) {
        StoryDialogueSpoken *p=&story_dialogue_spoken[slot];
        if(!p->line.line) continue;
        const uint32_t actor=pool+slot*0xea0u,entity=WORD_AT(actor);
        if(story_elapsed(WORD_AT(0x007de318u),p->tick)>=60u || p->line.match!=story_npc_match()) {p->line.line=0;continue;}
        if(!guest_writable(entity,0x25cu) || WORD_AT(entity+0x7cu)!=actor || WORD_AT(entity+0x258u)!=p->line.spawn ||
           WORD_AT(entity+0x2cu)==p->entity) continue;
        if((int32_t)WORD_AT(actor+0xe8cu)<0) {
            story_dialogue_replay=1;
            guest_call(sub_00164C40,4,actor,p->line.line,p->line.flags,0u);
            story_dialogue_replay=0;
        }
        p->line.line=0;
    }
    /* 15EAE0 is host AI and owns the ordinary lip-track update. Run only its
       independent cosmetic audio-clock child on current guest replicas. */
    for(unsigned slot=story_npc_humans();slot<32u;slot++) {
        const uint32_t actor=pool+slot*0xea0u;
        if(story_npc_replica_valid(WORD_AT(actor),0) && WORD_AT(actor+0xe90u))
            guest_call(sub_001CB260,1,actor);
    }
    restore_registers(&saved);
}
static void story_dialogue_send(uint32_t frame,StoryDialogue *s)
{
    const uint32_t node=WORD_AT(0x00774028u);
    if(!s->line || s->line>0x1ffffu || frame<1024u || !guest_writable(frame-1024u,1024u) || !guest_writable(node,0x35u)) return;
    s->magic=STORY_DIALOGUE_MAGIC;s->match=story_npc_match();
    s->serial=++story_dialogue_serial;if(!s->serial) s->serial=++story_dialogue_serial;
    const uint32_t buffer=frame-128u;WORD_AT(buffer)=0;
    memcpy((void *)((uintptr_t)(buffer+4u)+g_xbox_mem_offset),s,sizeof *s);
    GuestRegisters saved;save_registers(&saved);g_esp=frame-768u;
    guest_call(sub_00353A90,5,node,0x1eu,buffer,(uint32_t)sizeof *s+4u,1u);
    restore_registers(&saved);
}
#endif

void pc_story_network_dialogue(void (*original)(void))
{
#ifdef _WIN32
    const uint32_t frame=g_esp;
    const int capture=!story_dialogue_replay && story_dialogue_session() &&
        WORD_AT(0x0076b140u)==1u && guest_writable(frame,20u);
    StoryDialogue s;memset(&s,0,sizeof s);
    uint32_t actor=0;int age=0;
    if(!story_dialogue_replay && story_dialogue_session() && WORD_AT(0x0076b140u)==2u && guest_writable(frame,20u) &&
       WORD_AT(frame)==0x00233defu) {
        const uint32_t pool=WORD_AT(0x007356d8u),speaker=WORD_AT(frame+4u);
        if(pool && speaker>=pool && (speaker-pool)%0xea0u==0 && (speaker-pool)/0xea0u<32u && guest_writable(speaker,0xea0u) &&
           guest_writable(WORD_AT(speaker),0x2e8u) &&
           (age=story_dialogue_paired((speaker-pool)/0xea0u,WORD_AT(frame+8u),1))!=0 &&
           story_dialogue_adopt(WORD_AT(frame+16u),WORD_AT(speaker+0xe8cu),WORD_AT(speaker),age)) {g_esp=frame+4u;return;}
    }
    if(capture) {
        actor=WORD_AT(frame+4u);const uint32_t pool=WORD_AT(0x007356d8u);
        if(pool && actor>=pool && (actor-pool)%0xea0u==0 && (actor-pool)/0xea0u<32u && guest_writable(actor,0xea0u)) {
            const uint32_t entity=WORD_AT(actor);
            if(guest_writable(entity,0x25cu) && WORD_AT(entity+0x7cu)==actor) {
                s.magic=STORY_DIALOGUE_MAGIC;s.match=story_npc_match();s.slot=(actor-pool)/0xea0u;
                s.spawn=WORD_AT(entity+0x258u);s.line=WORD_AT(frame+8u);s.flags=WORD_AT(frame+12u);
            }
        }
    }
#endif
    original();
#ifdef _WIN32
    if(s.magic && !(s.flags&~0x1ffffu) && (int32_t)WORD_AT(actor+0xe8cu)>=0) story_dialogue_send(frame,&s);
#endif
}

/*164310 plays a line without a speaker in the level, such as radio messages.
  Only the level script's call (233E04) is mission speech. */
void pc_story_network_radio(void (*original)(void))
{
#ifdef _WIN32
    const uint32_t frame=g_esp;
    const int script=!story_dialogue_replay && story_dialogue_session() && guest_writable(frame,16u) && WORD_AT(frame)==0x00233e09u;
    StoryDialogue s;memset(&s,0,sizeof s);int age;
    if(script) {
        s.slot=STORY_DIALOGUE_RADIO;s.line=WORD_AT(frame+4u);s.flags=WORD_AT(frame+8u);
        const uint32_t voice=WORD_AT(s.flags&0x40000000u?0x0074c400u:0x0074c3e4u);
        if(WORD_AT(0x0076b140u)==2u && (age=story_dialogue_paired(s.slot,s.line,1))!=0 &&
           story_dialogue_adopt(WORD_AT(frame+12u),voice,0u,age)) {g_esp=frame+4u;return;}
    }
#endif
    original();
#ifdef _WIN32
    if(script && WORD_AT(0x0076b140u)==1u && !(s.flags&~0x4001ffffu)) story_dialogue_send(frame,&s);
#endif
}
