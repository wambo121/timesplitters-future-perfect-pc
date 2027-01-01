/* Peers name level objects by entity+230. Stock2402B0 and240290 take it from a
   private counter,519750. A host also counts bodies, drops and pickups that a
   guest receives instead of creating, so objects of a later level section got
   different numbers: a guest's shot at the mission2 tank named a pickup on the
   host. Derive the number from authored data both peers share. Bodies(8) and
   pickups(64) keep the host's number, which their own snapshots carry. */
#ifdef _WIN32
#define STORY_NUMBER_MARK 0x20000000u
static uint32_t story_number_hash(uint32_t entity)
{
    uint32_t hash=2166136261u;
    const uint32_t words[]={WORD_AT(entity+0x20u),WORD_AT(entity+0x60u),WORD_AT(entity+0x94u)&0xffffu,
        WORD_AT(entity+0x64u),WORD_AT(entity+0x68u),WORD_AT(entity+0x6cu)};
    for(unsigned i=0;i<sizeof words/sizeof *words;i++) for(unsigned k=0;k<4u;k++)
        hash=(hash^((words[i]>>(k*8u))&0xffu))*16777619u;
    return hash&(STORY_NUMBER_MARK-1u);
}
static int story_number_used(uint32_t number,uint32_t self)
{
    const uint32_t pool=WORD_AT(0x0072f5e8u),count=WORD_AT(0x007b4facu);
    if(!count || count>0x4000u || !guest_writable(pool,count*0x2e8u)) return 0;
    for(uint32_t i=0;i<count;i++) {
        const uint32_t entity=pool+i*0x2e8u;
        if(entity!=self && WORD_AT(entity+0x20u) && !(WORD_AT(entity+0x28u)&0x80000000u) &&
           WORD_AT(entity+0x230u)==number) return 1;
    }
    return 0;
}
#endif
/* slot: stack argument that holds the entity, 1 for240290 and 2 for2402B0. */
void pc_story_network_number(void (*original)(void),unsigned slot)
{
#ifdef _WIN32
    const uint32_t entity=guest_writable(g_esp,(slot+1u)*4u)?WORD_AT(g_esp+slot*4u):0u;
#endif
    original();
#ifdef _WIN32
    if(!story_network_session() || !guest_writable(entity,0x2e8u)) return;
    const uint32_t type=WORD_AT(entity+0x20u);
    if(!type || type==8u || type==64u) return;
    uint32_t number=story_number_hash(entity);
    while(story_number_used(STORY_NUMBER_MARK|number,entity)) number=(number+1u)&(STORY_NUMBER_MARK-1u);
    WORD_AT(entity+0x230u)=STORY_NUMBER_MARK|number;
#endif
}
