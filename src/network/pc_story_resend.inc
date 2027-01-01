/* Original 3538C5 stamps some reliable packets (doors, hits, objects) with the
   low bits of match number 541CD8. 35588B ignores a packet whose number is not
   the receiver's, without acknowledging it. A campaign transition raises the
   number in the same frame play ends, so a packet still unanswered then was
   repeated with its old number until 353088 removed the healthy player after
   twenty tries, about a minute later. Nobody can accept such a packet any more:
   take it out of the resend table 76ADF0 before352FF0 counts another try. */
#ifdef _WIN32
#define STORY_RESEND_SLOTS 0x800u
#define STORY_RESEND_SIZE 0x114u
static int story_resend_expired(uint32_t entry,uint8_t number)
{
    const uint8_t *row=(const uint8_t *)((uintptr_t)entry+g_xbox_mem_offset),*packet=row+6u;
    uint16_t size;memcpy(&size,row+0x106u,sizeof size);
    if(!(row[0x110]&1u) || !packet[1] || size<4u) return 0;
    const unsigned at=packet[1]>>4;
    if(size!=4u && at>=size-4u) return 0;
    const unsigned stamped=(size==4u?packet[1]:(unsigned)(packet[4u+at]^packet[1]))&15u;
    return stamped!=(number&15u);
}
#endif
void pc_story_network_resend(void (*original)(void))
{
#ifdef _WIN32
    const uint32_t table=WORD_AT(0x0076adf0u);
    if(story_network_session() && WORD_AT(0x0076b108u) &&
       guest_writable(table,STORY_RESEND_SLOTS*STORY_RESEND_SIZE)) {
        const uint8_t number=*((const uint8_t *)((uintptr_t)0x00541cd8u+g_xbox_mem_offset));
        for(unsigned i=0;i<STORY_RESEND_SLOTS;i++) {
            const uint32_t entry=table+i*STORY_RESEND_SIZE;
            if(!story_resend_expired(entry,number)) continue;
            uint8_t *row=(uint8_t *)((uintptr_t)entry+g_xbox_mem_offset);
            fprintf(stderr,"[PC-STORY-RESEND] dropped type=%02X peer=%u tries=%u match=%u scene=%u role=%u\n",
                row[6],WORD_AT(entry),row[0x10c],number,WORD_AT(0x0079094cu),WORD_AT(0x0076b140u));
            /* Same free state as the original acknowledgement and 3530F0. */
            WORD_AT(entry)=UINT32_MAX;row[4]=row[5]=0xffu;memset(row+6u,0,0xffu);
            WORD_AT(entry+0x108u)=0;row[0x10c]=0;WORD_AT(entry+0x110u)&=~1u;
        }
    }
#endif
    original();
}
