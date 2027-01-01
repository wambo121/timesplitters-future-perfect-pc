/* 35D150 writes the received feet of a remote player straight into the local
   body. The packet is a third of a second old over the relay, so on a fast
   vertical lift the partner hovered up to 1.8 m above the local platform.
   Actor+C04 names the object a body stands on. While the received height
   matches where that object was during the last moments, the partner is riding:
   keep the height the local platform gives. Jumps, steps and resting floors
   keep the received height. */
#ifdef _WIN32
#define STORY_RIDE_TICKS 64u
static struct {uint32_t ground,tick,count;float height[STORY_RIDE_TICKS];uint32_t at[STORY_RIDE_TICKS];} story_ride[2];
static float story_ride_float(uint32_t address) {const uint32_t v=WORD_AT(address);float f;memcpy(&f,&v,sizeof f);return f;}
/* Returns how far the ground travelled vertically within the last second. */
static float story_ride_travel(unsigned slot,uint32_t ground)
{
    const uint32_t tick=WORD_AT(0x007de318u),rate=WORD_AT(0x004e8cecu);
    const float now=story_ride_float(ground+0x68u);
    if(story_ride[slot].ground!=ground || (int32_t)(tick-story_ride[slot].tick)<0) {
        memset(&story_ride[slot],0,sizeof story_ride[slot]);story_ride[slot].ground=ground;
    }
    const unsigned i=story_ride[slot].count++%STORY_RIDE_TICKS;
    story_ride[slot].tick=tick;story_ride[slot].height[i]=now;story_ride[slot].at[i]=tick;
    float low=now,high=now;
    const unsigned n=story_ride[slot].count<STORY_RIDE_TICKS?story_ride[slot].count:STORY_RIDE_TICKS;
    for(unsigned k=0;k<n;k++) if(tick-story_ride[slot].at[k]<=rate) {
        if(story_ride[slot].height[k]<low) low=story_ride[slot].height[k];
        if(story_ride[slot].height[k]>high) high=story_ride[slot].height[k];
    }
    return high-low;
}
#endif
void pc_story_network_ride(void (*original)(void))
{
#ifdef _WIN32
    uint32_t context=0,body=0,actor=0,ground=0;unsigned slot=2;float height=0,base=0,travel=0;
    if(story_network_session() && guest_writable(g_esi,4u) && guest_writable(WORD_AT(g_esi),1u)) {
        slot=*((const uint8_t *)((uintptr_t)WORD_AT(g_esi)+g_xbox_mem_offset))&15u;
        if(slot<2u) {
            context=WORD_AT(0x007b0c48u)+slot*0x1584u;
            if(guest_writable(context,0x1584u) && WORD_AT(context+0x114u)==2u) body=WORD_AT(context+0x14u);
            if(body && guest_writable(body,0x2e8u)) actor=WORD_AT(body+0x7cu);
            if(actor && guest_writable(actor,0xea0u)) ground=WORD_AT(actor+0xc04u);
            if(ground && !guest_writable(ground,0x2e8u)) ground=0;
        }
        if(ground) {
            height=story_ride_float(context+0xacu);base=story_ride_float(ground+0x68u);
            travel=story_ride_travel(slot,ground);
        } else if(slot<2u) story_ride[slot].ground=0;
    }
#endif
    original();
#ifdef _WIN32
    if(!ground || travel<0.05f || WORD_AT(context+0x14u)!=body || WORD_AT(context+0x114u)!=2u) return;
    const float stand=height-base,late=story_ride_float(context+0xacu)-stand-base;
    /* Only a height the platform itself passed, or is about to pass, is late. */
    if(stand<-0.5f || stand>0.5f || late>travel+0.35f || late<-travel-0.35f) return;
    uint32_t v;memcpy(&v,&height,sizeof v);
    WORD_AT(context+0xacu)=v;WORD_AT(body+0x68u)=v;WORD_AT(actor+0xbfcu)=v;
#endif
}
