/* Problem reports in Story co-op. The partner gets the number and category of a
   report only; each machine stores its own picture and values under that number.
   The match value leaves the reload epoch out, so a report right after a
   checkpoint restart still reaches a partner who has not reloaded yet. */
#ifdef _WIN32
#include "pc_report.h"
#include "../diagnostics/pc_build_version.h"
typedef struct StoryReport {uint32_t magic,match,id,category;} StoryReport;
#define STORY_REPORT_MAGIC 0x31505253u
enum {STORY_REPORT_PROPS=24u};
#define STORY_REPORT_REACH 30.f
/* Wider than story_progress_session: cutscenes and Game Over count too. */
static int story_report_session(void)
{return story_network_session() && WORD_AT(0x0076b108u) && WORD_AT(0x0079094cu)<100u;}
static int story_report_add(char *text,int used,const char *format,...)
{
    if(used<0 || used>=PC_REPORT_VALUES) return used;
    va_list args;va_start(args,format);
    const int n=vsnprintf(text+used,(size_t)(PC_REPORT_VALUES-used),format,args);va_end(args);
    if(n<0 || n>=PC_REPORT_VALUES-used) {text[used]=0;return used;} /* whole lines only */
    return used+n;
}
/* No names, codes, paths or addresses. Returns static text of the game thread. */
static const char *story_report_values(void)
{
    static char text[PC_REPORT_VALUES];char record[PC_REPORT_LINE];
    PcDebugSnapshot debug;pc_debug_snapshot(&debug);
    int used=story_report_add(text,0,"[PC-REPORT] version=%s role=%u fps=%.1f frame_ms=%.1f rtt_ms=%.1f cue=%08X cue_active=%u\n",
        pc_build_version(),WORD_AT(0x0076b140u),debug.fps,debug.frame_ms,debug.latency_ms,story_cine_cue_tag,story_cine_cue_active);
    /* The recorder is silent in movies and while loading; say where this was. */
    const uint32_t bookmarks=WORD_AT(0x0075f5d0u);
    used=story_report_add(text,used,"[PC-REPORT] mission=%u scene=%u stage=%u phase=%u tick=%u state=%u flags=%X section=%08X cp=%X\n",
        story_lobby_mission,WORD_AT(0x0079094cu),story_pending_stage,WORD_AT(0x0076b1a4u),WORD_AT(0x007de318u),WORD_AT(0x007de30cu),
        WORD_AT(0x007de458u),WORD_AT(0x007de314u),guest_writable(bookmarks,8u)?WORD_AT(bookmarks+4u):0u);
    if(story_record_line(record,sizeof record,story_record_ms())) used=story_report_add(text,used,"%s\n",record);
    const unsigned actors=WORD_AT(0x0074c37cu);
    for(unsigned i=0;i<actors && i<32u;i++) {
        const uint32_t actor=WORD_AT(0x007a3580u+i*4u);
        if(!guest_writable(actor,0xea0u)) continue;
        const uint32_t entity=WORD_AT(actor);
        if(!guest_writable(entity,0x2e8u)) continue;
        used=story_report_add(text,used,"[PC-REPORT] actor id=%u kind=%08X pos=%.2f,%.2f,%.2f hp=%.1f weapon=%u flags=%08X\n",
            WORD_AT(actor+8u),WORD_AT(actor+0x48u),story_record_float(entity+0x64u),story_record_float(entity+0x68u),
            story_record_float(entity+0x6cu),story_record_float(entity+0x1ccu),WORD_AT(actor+0x94u),WORD_AT(entity+0x28u));
    }
    /* The nearest shared props around the local player. */
    const uint32_t context=story_cine_local_context(),body=context?WORD_AT(context+0x14u):0u;
    float last=-1.f;unsigned last_index=0;
    for(unsigned n=0;guest_writable(body,0x2e8u) && n<STORY_REPORT_PROPS;n++) {
        float best=STORY_REPORT_REACH*STORY_REPORT_REACH;unsigned index=STORY_PROP_COUNT;
        for(unsigned i=0;i<STORY_PROP_COUNT && story_props[i].key;i++) {
            const uint32_t entity=story_props[i].entity;
            if(!story_props[i].alive || !guest_writable(entity,0x2e8u)) continue;
            float distance=0.f;
            for(unsigned axis=0;axis<3u;axis++) {
                const float d=story_record_float(entity+0x64u+axis*4u)-story_record_float(body+0x64u+axis*4u);distance+=d*d;
            }
            if(distance<last || (distance==last && i<=last_index)) continue; /* listed already */
            if(distance<best) {best=distance;index=i;}
        }
        if(index==STORY_PROP_COUNT) break;
        const StoryProp *p=&story_props[index];last=best;last_index=index;
        used=story_report_add(text,used,"[PC-REPORT] prop key=%X pos=%.2f,%.2f,%.2f hp=%.1f broken=%u claimed=%u heard=%X dist=%.1f\n",
            p->key,story_record_float(p->entity+0x64u),story_record_float(p->entity+0x68u),story_record_float(p->entity+0x6cu),
            story_record_float(p->entity+0x1ccu),p->broken,p->claimed,p->heard_state.flags,sqrtf(best));
    }
    return text;
}
static int story_report_receive(uint32_t peer,uint32_t payload,uint32_t type,uint32_t length)
{
    if(type!=0x1eu || !guest_writable(payload,4u) || WORD_AT(payload)!=STORY_REPORT_MAGIC) return 0;
    if(length<sizeof(StoryReport) || length>sizeof(StoryReport)+4u || !guest_writable(payload,sizeof(StoryReport)) ||
       !guest_writable(peer,0x40u) || !story_report_session()) return 1;
    StoryReport r;memcpy(&r,(const void *)((uintptr_t)payload+g_xbox_mem_offset),sizeof r);
    const uint32_t role=WORD_AT(0x0076b140u);
    if(!r.id || r.category>PC_REPORT_CATEGORIES || r.match!=story_npc_base_match() ||
       (role==1u?story_peer_slot(peer)>=4u:role!=2u || WORD_AT(peer)!=WORD_AT(0x00774040u))) return 1;
    if(r.category) pc_report_category(r.id,r.category);
    else pc_report_begin(r.id,0,story_report_values(),pc_report_clock());
    return 1;
}
static void story_report_frame(void)
{
    const int active=story_report_session();
    pc_report_session(active,active?story_npc_base_match():0u);
    PcReportEvent event;
    while(pc_report_take(&event)) {
        if(event.category) pc_report_category(event.id,event.category);
        else if(!active || !pc_report_begin(event.id,1,story_report_values(),pc_report_clock())) continue;
        if(!active) continue;
        const StoryReport r={STORY_REPORT_MAGIC,story_npc_base_match(),event.id,event.category};
        story_snapshot_send(&r,sizeof r);
    }
    pc_report_poll(pc_report_clock());
}
#endif
