/* Play recorder for co-op test sessions. Both peers write the same bounded line
   four times a second to their own session log, so a host and a guest log of
   one evening can be laid over each other. Names, codes and addresses stay out. */
#ifdef _WIN32
#include "pc_report.h"
#define STORY_RECORD_MS 250u
static float story_record_float(uint32_t address)
{
    float value;memcpy(&value,(const void *)((uintptr_t)address+g_xbox_mem_offset),4u);
    return isfinite(value) && fabsf(value)<1000000.f?value:0.f;
}
/* UTC in Unix milliseconds, so the lines of two computers can be laid side by side. */
static unsigned long long story_record_ms(void)
{
    FILETIME now;GetSystemTimeAsFileTime(&now);
    /* 100 ns since1601 to Unix milliseconds. */
    return ((((unsigned long long)now.dwHighDateTime<<32)|now.dwLowDateTime)-116444736000000000ull)/10000u;
}
/* Returns the written length, or0 when there is nothing to record. */
static int story_record_line(char *text,size_t size,unsigned long long ms)
{
    const unsigned count=story_npc_humans();
    const uint32_t contexts=WORD_AT(0x007b0c48u),bookmarks=WORD_AT(0x0075f5d0u);
    if(!story_progress_session() || !guest_writable(contexts,count*0x1584u)) return 0;
    int used=snprintf(text,size,"[PC-STORY-REC] v=1 ms=%llu role=%u tick=%u epoch=%u scene=%u state=%u flags=%X section=%08X zones=%X cp=%X",
        ms,WORD_AT(0x0076b140u),WORD_AT(0x007de318u),story_reload_epoch,WORD_AT(0x0079094cu),WORD_AT(0x007de30cu),
        WORD_AT(0x007de458u),WORD_AT(0x007de314u),WORD_AT(0x0078cdc8u),
        guest_writable(bookmarks,8u)?WORD_AT(bookmarks+4u):0u);
    for(unsigned slot=0;slot<count && used>0 && (size_t)used<size;slot++) {
        const uint32_t context=contexts+slot*0x1584u,entity=WORD_AT(context+0x14u);
        if(WORD_AT(context)!=slot || !entity || !guest_writable(entity,0x1d0u)) continue;
        const uint32_t actor=WORD_AT(entity+0x7cu);
        used+=snprintf(text+used,size-(size_t)used," p%u=%.2f,%.2f,%.2f,%.1f,%.1f,%.1f,%u,%u",slot,
            story_record_float(context+0xa8u),story_record_float(context+0xacu),story_record_float(context+0xb0u),
            story_record_float(context+0x100u),story_record_float(context+0x104u),story_record_float(entity+0x1ccu),
            guest_writable(actor,0xea0u)?WORD_AT(actor+0x94u):0u,WORD_AT(context+0x114u));
    }
    return used>0 && (size_t)used<size?used:0;
}
static void story_record_frame(void)
{
    static int enabled=-1;static unsigned long long last;
    if(enabled<0) {const char *value=getenv("TSFP_STORY_RECORD");enabled=value && *value=='1';}
    const unsigned long long ms=story_record_ms();
    if(ms>=last && ms-last<STORY_RECORD_MS) return;
    char text[640];
    if(story_record_line(text,sizeof text,ms)) {
        last=ms;pc_report_history(text,pc_report_clock()); /* kept only while reports are on */
        if(enabled) fprintf(stderr,"%s\n",text);
    }
}
#endif
