/* Checkpoint and join state owned by the host. The original checkpoint buffers
   hold level-table order, booleans and numbers: both peers build the same rows
   from the same mission file. Entity handles in them stay local; a guest never
   adopts a pointer, callback or handle from the host. */
#ifdef _WIN32
extern void sub_0006A850(void),sub_0006B8B0(void),sub_0006BA10(void);
extern void sub_00227C90(void),sub_00227D60(void),sub_00234320(void),sub_00237500(void);
#define STORY_SNAPSHOT_BYTES 65536u
#define STORY_SNAPSHOT_PART 224u
#define STORY_SNAPSHOT_PARTS ((STORY_SNAPSHOT_BYTES+STORY_SNAPSHOT_PART-1u)/STORY_SNAPSHOT_PART)
#define STORY_SNAPSHOT_HEAD_MAGIC 0x31485353u
#define STORY_SNAPSHOT_PART_MAGIC 0x31505353u
#define STORY_SNAPSHOT_ASK_MAGIC 0x31415353u
enum {STORY_SNAPSHOT_CHECKPOINT,STORY_SNAPSHOT_LIVE,STORY_SNAPSHOT_KINDS};
typedef struct StorySnapshotHead {uint32_t magic,base,kind,id,bytes,checksum;} StorySnapshotHead;
typedef struct StorySnapshotPart {uint32_t magic,base,kind,id,offset,length;uint8_t bytes[STORY_SNAPSHOT_PART];} StorySnapshotPart;
_Static_assert(sizeof(StorySnapshotPart)+4u<=256u,"Stock snapshot message limit");
typedef struct StorySnapshotSpan {uint32_t address,bytes,stride;} StorySnapshotSpan;
typedef struct StorySnapshot {
    uint32_t id,bytes,checksum,cursor,received,tick;
    int complete;
    uint8_t have[STORY_SNAPSHOT_PARTS],data[STORY_SNAPSHOT_BYTES];
} StorySnapshot;
static StorySnapshot story_snapshots[STORY_SNAPSHOT_KINDS];
static uint8_t story_snapshot_scratch[STORY_SNAPSHOT_BYTES],story_snapshot_raw[STORY_SNAPSHOT_BYTES];
static uint32_t story_snapshot_id,story_snapshot_live_nonce,story_snapshot_live_tick;
static int story_snapshot_live_wanted;
static uint32_t story_snapshot_checksum(const uint8_t *bytes,uint32_t count)
{
    uint32_t hash=2166136261u;
    for(uint32_t i=0;i<count;i++) hash=(hash^bytes[i])*16777619u;
    return hash;
}
/* World rows are mostly zero. Pairs of a zero count and a literal count keep
   the transfer short enough to finish before the host starts reloading. */
static uint32_t story_snapshot_pack(const uint8_t *in,uint32_t bytes,uint8_t *out)
{
    uint32_t read=0,write=0;
    while(read<bytes) {
        uint32_t zeros=0,literals=0;
        while(read<bytes && zeros<255u && !in[read]) {++read;++zeros;}
        while(read+literals<bytes && literals<255u &&
              (in[read+literals] || (read+literals+1u<bytes && in[read+literals+1u]))) ++literals;
        if(write+2u+literals>STORY_SNAPSHOT_BYTES) return 0;
        out[write++]=(uint8_t)zeros;out[write++]=(uint8_t)literals;
        memcpy(out+write,in+read,literals);write+=literals;read+=literals;
    }
    return write;
}
static uint32_t story_snapshot_unpack(const uint8_t *in,uint32_t bytes,uint8_t *out)
{
    uint32_t read=0,write=0;
    while(read<bytes) {
        if(bytes-read<2u) return 0;
        const uint32_t zeros=in[read],literals=in[read+1u];read+=2u;
        if(literals>bytes-read || zeros+literals>STORY_SNAPSHOT_BYTES-write) return 0;
        memset(out+write,0,zeros);write+=zeros;
        memcpy(out+write,in+read,literals);write+=literals;read+=literals;
    }
    return write;
}
static uint32_t story_snapshot_parts(uint32_t bytes)
{ return (bytes+STORY_SNAPSHOT_PART-1u)/STORY_SNAPSHOT_PART; }
/* Rows with a stride start with this peer's entity handle. */
static unsigned story_snapshot_spans(StorySnapshotSpan *spans,uint32_t *total)
{
    const uint32_t scripts=WORD_AT(0x0075cca8u),scene=WORD_AT(0x0079094cu);
    *total=0;
    if(!scripts || scripts>4096u) return 0;
    GuestRegisters saved;save_registers(&saved);
    const uint32_t level=guest_call(sub_0006A850,1,scene);
    restore_registers(&saved);
    if(!level || !guest_writable(level,0xdcu)) return 0;
    const uint32_t entities=WORD_AT(level+0x10u),autos=WORD_AT(level+0x88u),props=WORD_AT(level+0x18u);
    const uint32_t objectives=(scene==0x65u?0u:WORD_AT(0x0075ccb8u))+0x2du,variables=WORD_AT(0x0075c150u);
    if(entities>4096u || autos>4096u || props>4096u || objectives>4096u || variables>512u) return 0;
    const StorySnapshotSpan all[6]={
        {WORD_AT(0x0075cca4u),scripts*16u,0},{WORD_AT(0x0075c144u),objectives*8u,0},
        {WORD_AT(0x0075c140u),variables,0},{WORD_AT(0x006f2ed8u),entities*0x14u,0x14u},
        {WORD_AT(0x006f1e1cu),autos*0x14u,0x14u},{WORD_AT(0x006f32e0u),props*4u,0}};
    uint32_t bytes=4u;
    for(unsigned i=0;i<6u;i++) {
        if(all[i].bytes && (!all[i].address || !guest_writable(all[i].address,all[i].bytes))) return 0;
        spans[i]=all[i];bytes+=all[i].bytes;
    }
    if(bytes>STORY_SNAPSHOT_BYTES) return 0;
    *total=bytes;return 6u;
}
static uint32_t story_snapshot_read(uint8_t *out,uint32_t world)
{
    StorySnapshotSpan spans[6];uint32_t total;const unsigned count=story_snapshot_spans(spans,&total);
    if(!count) return 0;
    memcpy(out,&world,4u);out+=4u;
    for(unsigned i=0;i<count;i++) {
        if(spans[i].bytes) memcpy(out,(const void *)((uintptr_t)spans[i].address+g_xbox_mem_offset),spans[i].bytes);
        out+=spans[i].bytes;
    }
    return total;
}
static int story_snapshot_write(const uint8_t *in,uint32_t bytes,int own)
{
    StorySnapshotSpan spans[6];uint32_t total;const unsigned count=story_snapshot_spans(spans,&total);
    if(!count || total!=bytes) return 0;
    in+=4u;
    for(unsigned i=0;i<count;i++) {
        uint8_t *out=(uint8_t *)((uintptr_t)spans[i].address+g_xbox_mem_offset);
        if(own || !spans[i].stride) {if(spans[i].bytes) memcpy(out,in,spans[i].bytes);}
        else for(uint32_t row=0;row<spans[i].bytes;row+=spans[i].stride)
            memcpy(out+row+4u,in+row+4u,spans[i].stride-4u);
        in+=spans[i].bytes;
    }
    return 1;
}
static void story_snapshot_send(const void *message,uint32_t bytes)
{
    const uint32_t frame=g_esp,node=WORD_AT(0x00774028u),buffer=frame-512u;
    if(frame<2048u || !guest_writable(frame-2048u,2048u) || !guest_writable(node,0x35u)) return;
    WORD_AT(buffer)=0;memcpy((void *)((uintptr_t)(buffer+4u)+g_xbox_mem_offset),message,bytes);
    GuestRegisters saved;save_registers(&saved);g_esp=frame-1024u;
    guest_call(sub_00353A90,5,node,0x1eu,buffer,bytes+4u,1u);
    restore_registers(&saved);
}
/* Packs the rows left in story_snapshot_raw. */
static void story_snapshot_publish(unsigned kind,uint32_t raw)
{
    StorySnapshot *s=&story_snapshots[kind];
    const uint32_t bytes=story_snapshot_pack(story_snapshot_raw,raw,s->data);
    if(!++story_snapshot_id) ++story_snapshot_id;
    s->id=story_snapshot_id;s->bytes=bytes;s->cursor=0;s->complete=1;
    s->checksum=story_snapshot_checksum(s->data,bytes);
}
/* Capture right after the original checkpoint wrote its buffers. */
static void story_snapshot_capture(uint32_t world)
{
    story_snapshot_publish(STORY_SNAPSHOT_CHECKPOINT,story_snapshot_read(story_snapshot_raw,world));
}
/* A late join needs the running mission, not the last checkpoint. Borrow the
   original serializers and return their buffers to the real checkpoint. */
static void story_snapshot_live(uint32_t nonce)
{
    /* A restarted game counts its join requests from one again. Only repeats
       of the request in progress reuse the prepared state. */
    const uint32_t tick=WORD_AT(0x007de318u);
    if(!nonce || (nonce==story_snapshot_live_nonce && (uint32_t)(tick-story_snapshot_live_tick)<300u)) return;
    StorySnapshot *s=&story_snapshots[STORY_SNAPSHOT_LIVE];
    const uint32_t bytes=story_snapshot_read(story_snapshot_scratch,0u);
    if(!bytes) return;
    GuestRegisters saved;save_registers(&saved);
    guest_call(sub_0006B8B0,0);guest_call(sub_00227C90,1,WORD_AT(0x0075f5d0u));guest_call(sub_00234320,0);
    restore_registers(&saved);
    story_snapshot_publish(STORY_SNAPSHOT_LIVE,story_snapshot_read(story_snapshot_raw,WORD_AT(0x0078cd54u)));
    (void)story_snapshot_write(story_snapshot_scratch,bytes,1);
    story_snapshot_live_nonce=nonce;story_snapshot_live_tick=tick;
    const StorySnapshotHead head={STORY_SNAPSHOT_HEAD_MAGIC,story_npc_base_match(),STORY_SNAPSHOT_LIVE,s->id,s->bytes,s->checksum};
    story_snapshot_send(&head,sizeof head);
}
static void story_snapshot_expect(unsigned kind,uint32_t id,uint32_t bytes,uint32_t checksum)
{
    StorySnapshot *s=&story_snapshots[kind];
    if(!id || bytes>STORY_SNAPSHOT_BYTES || s->id==id) return;
    s->id=id;s->bytes=bytes;s->checksum=checksum;s->received=0;s->complete=!bytes;
    s->tick=WORD_AT(0x007de318u);memset(s->have,0,sizeof s->have);
}
static void story_snapshot_clear(void)
{
    for(unsigned i=0;i<STORY_SNAPSHOT_KINDS;i++) {
        story_snapshots[i].id=story_snapshots[i].bytes=story_snapshots[i].cursor=0;story_snapshots[i].complete=0;
    }
    story_snapshot_live_nonce=0;story_snapshot_live_wanted=0;
}
static int story_snapshot_receive(uint32_t peer,uint32_t payload,uint32_t type,uint32_t length)
{
    if(type!=0x1eu || !guest_writable(payload,4u)) return 0;
    const uint32_t magic=WORD_AT(payload);
    if(magic!=STORY_SNAPSHOT_HEAD_MAGIC && magic!=STORY_SNAPSHOT_PART_MAGIC && magic!=STORY_SNAPSHOT_ASK_MAGIC) return 0;
    const uint32_t size=magic==STORY_SNAPSHOT_PART_MAGIC?(uint32_t)sizeof(StorySnapshotPart):(uint32_t)sizeof(StorySnapshotHead);
    if(length<size || length>size+4u || !guest_writable(payload,size) || !guest_writable(peer,4u)) return 1;
    if(magic!=STORY_SNAPSHOT_PART_MAGIC) {
        StorySnapshotHead h;memcpy(&h,(const void *)((uintptr_t)payload+g_xbox_mem_offset),sizeof h);
        if(h.base!=story_npc_base_match() || h.kind>=STORY_SNAPSHOT_KINDS) return 1;
        if(magic==STORY_SNAPSHOT_ASK_MAGIC) {
            if(WORD_AT(0x0076b140u)==1u && h.id==story_snapshots[h.kind].id) story_snapshots[h.kind].cursor=0;
        } else if(WORD_AT(0x0076b140u)==2u && WORD_AT(peer)==WORD_AT(0x00774040u) &&
                  h.kind==STORY_SNAPSHOT_LIVE && (story_snapshot_live_wanted || story_rejoin_pending))
            story_snapshot_expect(h.kind,h.id,h.bytes,h.checksum);
        return 1;
    }
    StorySnapshotPart p;memcpy(&p,(const void *)((uintptr_t)payload+g_xbox_mem_offset),sizeof p);
    if(WORD_AT(0x0076b140u)!=2u || WORD_AT(peer)!=WORD_AT(0x00774040u) ||
       p.base!=story_npc_base_match() || p.kind>=STORY_SNAPSHOT_KINDS) return 1;
    StorySnapshot *s=&story_snapshots[p.kind];
    if(p.id!=s->id || s->complete || p.offset>=s->bytes || p.offset%STORY_SNAPSHOT_PART ||
       p.length!=(s->bytes-p.offset<STORY_SNAPSHOT_PART?s->bytes-p.offset:STORY_SNAPSHOT_PART)) return 1;
    const uint32_t part=p.offset/STORY_SNAPSHOT_PART;
    s->tick=WORD_AT(0x007de318u);
    if(s->have[part]) return 1;
    memcpy(s->data+p.offset,p.bytes,p.length);s->have[part]=1;++s->received;
    if(s->received==story_snapshot_parts(s->bytes)) {
        if(story_snapshot_checksum(s->data,s->bytes)==s->checksum) s->complete=1;
        else {s->received=0;memset(s->have,0,sizeof s->have);}
    }
    return 1;
}
static void story_snapshot_send_part(unsigned kind)
{
    StorySnapshot *s=&story_snapshots[kind];
    StorySnapshotPart p={STORY_SNAPSHOT_PART_MAGIC,story_npc_base_match(),kind,s->id,s->cursor,0,{0}};
    p.length=s->bytes-s->cursor<STORY_SNAPSHOT_PART?s->bytes-s->cursor:STORY_SNAPSHOT_PART;
    memcpy(p.bytes,s->data+s->cursor,p.length);
    story_snapshot_send(&p,sizeof p);s->cursor+=STORY_SNAPSHOT_PART;
}
/* No ordinary frames run while the host reloads; hand over the rest first. */
static void story_snapshot_flush(void)
{
    StorySnapshot *s=&story_snapshots[STORY_SNAPSHOT_CHECKPOINT];
    for(unsigned burst=0;s->id && burst<32u && s->cursor<s->bytes;burst++) story_snapshot_send_part(STORY_SNAPSHOT_CHECKPOINT);
}
/* Spread the reliable parts over frames; an incomplete guest asks again. */
static void story_snapshot_frame(void)
{
    const uint32_t role=WORD_AT(0x0076b140u),tick=WORD_AT(0x007de318u);
    for(unsigned kind=0;kind<STORY_SNAPSHOT_KINDS;kind++) {
        StorySnapshot *s=&story_snapshots[kind];
        if(!s->id || !s->bytes) continue;
        if(role==1u) {
            for(unsigned burst=0;burst<4u && s->cursor<s->bytes;burst++) story_snapshot_send_part(kind);
        } else if(role==2u && !s->complete && (uint32_t)(tick-s->tick)>=90u) {
            const StorySnapshotHead ask={STORY_SNAPSHOT_ASK_MAGIC,story_npc_base_match(),kind,s->id,0,0};
            story_snapshot_send(&ask,sizeof ask);s->tick=tick;
        }
    }
}
/* Put a joined guest into the host's running mission through the original
   checkpoint restore steps, leaving inventories and its bookmark untouched. */
static void story_snapshot_join_frame(void)
{
    StorySnapshot *s=&story_snapshots[STORY_SNAPSHOT_LIVE];
    if(WORD_AT(0x0076b140u)!=2u || !story_snapshot_live_wanted || story_rejoin_pending ||
       story_context_start_pending || !s->id || !s->complete || WORD_AT(0x007de30cu)!=7u) return;
    story_snapshot_live_wanted=0;
    const uint32_t bytes=story_snapshot_read(story_snapshot_scratch,0u);
    const uint32_t raw=story_snapshot_unpack(s->data,s->bytes,story_snapshot_raw);
    if(!bytes || !raw || !story_snapshot_write(story_snapshot_raw,raw,0)) {
        fprintf(stderr,"[PC-STORY-SNAPSHOT] join state does not fit: host=%u local=%u\n",raw,bytes);return;
    }
    uint32_t world;memcpy(&world,story_snapshot_raw,4u);
    GuestRegisters saved;save_registers(&saved);
    guest_call(sub_0006BA10,0);guest_call(sub_00227D60,1,WORD_AT(0x0075f5d0u));
    WORD_AT(0x0078cd54u)=world;
    guest_call(sub_00237500,0);
    restore_registers(&saved);
    (void)story_snapshot_write(story_snapshot_scratch,bytes,1);
    fprintf(stderr,"[PC-STORY-SNAPSHOT] joined running mission bytes=%u\n",s->bytes);
}

/* An in-game cutscene adds 200 to the gameplay flags. Ordinary replication
   stops for it, but progress must still agree while it loads and plays. */
static int story_progress_session(void)
{
    const unsigned humans=story_npc_humans();
    return story_network_session() && story_pending_stage==1u && WORD_AT(0x0076b108u) &&
        WORD_AT(0x0076b1a4u)==15u && WORD_AT(0x0079094cu)<100u &&
        (WORD_AT(0x007de458u)&~0x20000200u)==0x00080008u && humans && humans<=4u;
}
/* Both peers evaluate the level scripts themselves, but a trigger can depend on
   something only the host simulates (an NPC group, a use event in flight). Tell
   guests which one-shot scripts have run, and start one they missed. */
#define STORY_SCRIPTS_MAGIC 0x31534353u
#define STORY_SCRIPTS_LIMIT 1792u
typedef struct StoryScripts {uint32_t magic,match,count,bits[STORY_SCRIPTS_LIMIT/32u];} StoryScripts;
_Static_assert(sizeof(StoryScripts)+4u<=256u,"Stock script message limit");
static uint8_t story_scripts_missing[STORY_SCRIPTS_LIMIT];
static uint32_t story_scripts_tick;
static int story_scripts_sent;
static StoryScripts story_scripts_pending,story_scripts_last;
static void story_scripts_reset(void)
{
    memset(story_scripts_missing,0,sizeof story_scripts_missing);
    memset(&story_scripts_pending,0,sizeof story_scripts_pending);
    memset(&story_scripts_last,0,sizeof story_scripts_last);story_scripts_sent=0;story_scripts_tick=0;
}
static uint32_t story_scripts_table(uint32_t *count)
{
    const uint32_t table=WORD_AT(0x0078cd90u);*count=WORD_AT(0x0075cca8u);
    return *count && *count<=STORY_SCRIPTS_LIMIT && table && guest_writable(table,*count*0x48u)?table:0u;
}
/* Speech and checkpoints have their own host channels; loops have no end. */
static int story_scripts_shared(uint32_t instance)
{
    const uint32_t row=WORD_AT(instance);
    if(!row || !guest_writable(row,0xc0u)) return 0;
    const uint32_t action=WORD_AT(row+8u);
    return action!=1u && action!=0x1bu && !(WORD_AT(row+0xb0u)&0x20u);
}
/* The original only evaluates rows available since the current checkpoint. */
static void story_scripts_active(uint32_t table,uint32_t count,uint8_t *active)
{
    const uint32_t list=WORD_AT(0x0078cd8cu),rows=WORD_AT(0x0078cdccu);
    memset(active,0,STORY_SCRIPTS_LIMIT);
    if(!rows || rows>count || !guest_writable(list,rows*4u)) return;
    for(uint32_t i=0;i<rows;i++) {
        const uint32_t offset=WORD_AT(list+i*4u)-table;
        if(offset<count*0x48u && !(offset%0x48u)) active[offset/0x48u]=1;
    }
}
static int story_scripts_receive(uint32_t peer,uint32_t payload,uint32_t type,uint32_t length)
{
    if(type!=0x1eu || !guest_writable(payload,4u) || WORD_AT(payload)!=STORY_SCRIPTS_MAGIC) return 0;
    if(length<sizeof(StoryScripts) || length>sizeof(StoryScripts)+4u || !guest_writable(payload,sizeof(StoryScripts)) ||
       WORD_AT(0x0076b140u)!=2u || !guest_writable(peer,4u) || WORD_AT(peer)!=WORD_AT(0x00774040u)) return 1;
    memcpy(&story_scripts_pending,(const void *)((uintptr_t)payload+g_xbox_mem_offset),sizeof story_scripts_pending);
    return 1;
}
static void story_scripts_frame(void)
{
    if(!story_progress_session() || WORD_AT(0x007de30cu)!=7u) return;
    uint32_t count;const uint32_t table=story_scripts_table(&count),role=WORD_AT(0x0076b140u),tick=WORD_AT(0x007de318u);
    if(!table) return;
    if(role==1u) {
        StoryScripts s={STORY_SCRIPTS_MAGIC,story_npc_match(),count,{0}};
        for(uint32_t i=0;i<count;i++) {
            const uint32_t instance=table+i*0x48u;
            /* A cutscene is under way as soon as its section starts loading. */
            const int cutscene=WORD_AT(instance+0x2cu) && WORD_AT(WORD_AT(instance)+8u)==0x18u;
            if((WORD_AT(instance+0x1cu) || WORD_AT(instance+0x30u) || cutscene) && story_scripts_shared(instance))
                s.bits[i/32u]|=1u<<(i%32u);
        }
        if(story_scripts_sent && (uint32_t)(tick-story_scripts_tick)<30u && !memcmp(&s,&story_scripts_last,sizeof s)) return;
        story_scripts_last=s;
        story_snapshot_send(&s,sizeof s);story_scripts_tick=tick;story_scripts_sent=1;return;
    }
    if(role!=2u || story_scripts_pending.magic!=STORY_SCRIPTS_MAGIC ||
       (story_scripts_sent && (uint32_t)(tick-story_scripts_tick)<30u)) return;
    story_scripts_tick=tick;story_scripts_sent=1;
    static uint8_t active[STORY_SCRIPTS_LIMIT];story_scripts_active(table,count,active);
    const StoryScripts s=story_scripts_pending;story_scripts_pending.magic=0;
    if(s.match!=story_npc_match() || s.count!=count || story_snapshot_live_wanted || story_context_start_pending) return;
    for(uint32_t i=0;i<count;i++) {
        const uint32_t instance=table+i*0x48u;
        const int missing=active[i] && (s.bits[i/32u]>>(i%32u)&1u) && !WORD_AT(instance+0x1cu) &&
            !WORD_AT(instance+0x30u) && !WORD_AT(instance+0x2cu) && story_scripts_shared(instance);
        if(!missing) {story_scripts_missing[i]=0;continue;}
        /* Allow two seconds for the guest's own trigger; a cutscene moves the
           whole party and must not wait for one. */
        if(WORD_AT(WORD_AT(instance)+8u)!=0x18u && ++story_scripts_missing[i]<4u) continue;
        story_scripts_missing[i]=0;
        *(uint16_t *)((uintptr_t)(instance+8u)+g_xbox_mem_offset)=1u;
        WORD_AT(instance+0x38u)=0;WORD_AT(instance+0x2cu)=1u;
        fprintf(stderr,"[PC-STORY-SCRIPTS] guest starts missed script=%u action=%u\n",i,WORD_AT(WORD_AT(instance)+8u));
    }
}
#endif
