/* Evidence for the game's own "problem with the disc" screen. The reader at
   00028D50 shows it when ReadFile pends but the thread's last-error word is
   not 997. Remember who wrote that word; print it only if the screen appears.
   The screen never returns, so the report has to be written before it. */
#ifdef _WIN32
#define STORY_DISC_WRITES 32u
typedef struct {uint32_t thread,fs,value,caller;} StoryDiscWrite;
static StoryDiscWrite story_disc_writes[STORY_DISC_WRITES];
static volatile long story_disc_next;
static uint32_t story_disc_thread(void)
{
    return (uint32_t)GetCurrentThreadId();
}
static uint32_t story_disc_word(void)
{
    if(!guest_writable(g_fs_base,8u)) return 0;
    const uint32_t slot=WORD_AT(g_fs_base+4u)+WORD_AT(0x00771368u)*4u;
    return guest_writable(slot,4u) && guest_writable(WORD_AT(slot),8u)?WORD_AT(slot)+4u:0u;
}
void pc_story_last_error(void (*original)(void))
{
    if(guest_writable(g_esp,8u)) {
        const unsigned long at=(unsigned long)InterlockedIncrement(&story_disc_next)-1u;
        StoryDiscWrite *w=&story_disc_writes[at%STORY_DISC_WRITES];
        w->thread=story_disc_thread();w->fs=g_fs_base;w->caller=WORD_AT(g_esp);w->value=WORD_AT(g_esp+4u);
    }
    original();
}
static void story_disc_report(FILE *out)
{
    const uint32_t word=story_disc_word();
    const unsigned long end=(unsigned long)story_disc_next;
    fprintf(out,"[PC-STORY-DISC] v=1 thread=%u fs=%08X word=%08X value=%u caller=%08X role=%u phase=%u scene=%u writes=%lu\n",
        story_disc_thread(),g_fs_base,word,word?WORD_AT(word):0u,guest_writable(g_esp,4u)?WORD_AT(g_esp):0u,
        WORD_AT(0x0076b140u),WORD_AT(0x0076b1a4u),WORD_AT(0x0079094cu),end);
    for(unsigned long i=end>STORY_DISC_WRITES?end-STORY_DISC_WRITES:0;i<end;i++) {
        const StoryDiscWrite *w=&story_disc_writes[i%STORY_DISC_WRITES];
        fprintf(out,"[PC-STORY-DISC] write=%lu thread=%u fs=%08X value=%u caller=%08X\n",i,w->thread,w->fs,w->value,w->caller);
    }
    fflush(out);
}
/* The first check after ReadFile (return address00028F86) looks only at the
   last-error word. The guest once lost a co-op session there although all
   bytes had arrived. Its OVERLAPPED lies at the caller's esp+20h; if that says
   success with data, return: the game then checks the same result itself and
   still shows this screen for a real failure. */
static int story_disc_delivered(void)
{
    return guest_writable(g_esp,0x2cu) && WORD_AT(g_esp)==0x00028f86u && !WORD_AT(g_esp+0x24u) && WORD_AT(g_esp+0x28u);
}
void pc_story_disc_screen(void (*original)(void))
{
    const int delivered=story_disc_delivered();
    story_disc_report(stderr);
    if(!delivered) {original();return;}
    fprintf(stderr,"[PC-STORY-DISC] data arrived; continuing\n");fflush(stderr);
    g_esp+=4u;
}
#else
void pc_story_last_error(void (*original)(void)) {original();}
void pc_story_disc_screen(void (*original)(void)) {original();}
#endif
