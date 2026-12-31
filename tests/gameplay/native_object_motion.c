/* Tick-only flyers and swinging scenery: original speed, eased drawn pose. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "gameplay/pc_native_object_motion.h"
ptrdiff_t g_xbox_mem_offset;int g_tsfp_native_timing_active;
#define F(a) (*pc_object_motion_float(a))
#define W(a) (*(uint32_t *)pc_object_motion_float(a))
static uint32_t object;static unsigned updates;static float seen;
static void guest(void)
{
    if(!W(0x4E7944u))return;
    ++updates;seen=F(object+0x64u);
    F(object+0x64u)+=.05f*(float)W(0x4E7944u);
    F(object+0x70u)=fmodf(F(object+0x70u)+3.f*F(0x4E794Cu),360.f);
    F(object+0x1a4u)+=.01f*F(0x4E794Cu);
}
static PcNativeStep frame(PcObjectMotions *all,PcNativeTiming *clock,int64_t now,int count)
{
    PcNativeStep step=pc_native_timing_step(clock,now,1440000,144,0);
    W(0x4E7944u)=step.game_ticks;F(0x4E794Cu)=step.game_delta;
    for(int i=0;i<count;i++) {
        object=0x1000u+(uint32_t)i*0x2e8u;
        pc_object_motion_update(all,object,i&1?PC_OBJECT_MOTION_FLYER:PC_OBJECT_MOTION_SWING,&step,guest);
        assert(F(0x4E794Cu)==step.game_delta);
    }
    return step;
}
int main(int argc,char **argv)
{
    void *memory=calloc(1,0x800000);assert(memory);(void)argc;(void)argv;
    g_xbox_mem_offset=(ptrdiff_t)memory;
    static PcObjectMotions all;PcNativeTiming clock={0};
    float x[4]={0},yaw[4]={0},swing=0.f;
    g_tsfp_native_timing_active=1;
    for(int i=0;i<=1440;i++) {
        frame(&all,&clock,1000000+i*10000,4);
        for(int n=0;n<4;n++) {
            const uint32_t o=0x1000u+(uint32_t)n*0x2e8u;
            if(i>5) {
                assert(fabsf(F(o+0x64u)-x[n]-.05f*60.f/144.f)<.0002f);
                assert(fabsf(remainderf(F(o+0x70u)-yaw[n],360.f)-3.f*60.f/144.f)<.002f);
            }
            x[n]=F(o+0x64u);yaw[n]=F(o+0x70u);
        }
        if(i>5)assert(fabsf(F(0x1000u+0x1a4u)-swing-.01f*60.f/144.f)<.0001f);
        swing=F(0x1000u+0x1a4u);
    }
    assert(updates==4u*600u && fabsf(seen-.05f*599.f)<.01f); /* logic never read an eased pose */
    /* A field a flyer does not own stays untouched between ticks. */
    F(0x12e8u+0x1a4u)=7.f;W(0x4E7944u)=0;
    PcNativeStep idle={0};idle.units_per_tick=10;idle.game_phase=5;object=0x12e8u;
    pc_object_motion_update(&all,object,PC_OBJECT_MOTION_FLYER,&idle,guest);assert(F(0x12e8u+0x1a4u)==7.f);
    /* Scripts and snapshots win at once, on tick and non-tick frames. */
    F(0x1000u+0x64u)=500.f;object=0x1000u;
    pc_object_motion_update(&all,object,PC_OBJECT_MOTION_SWING,&idle,guest);assert(F(0x1000u+0x64u)==500.f);
    F(0x1000u+0x64u)=900.f;frame(&all,&clock,1000000+1441*10000,1);
    assert(fabsf(F(0x1000u+0x64u)-900.f)<.06f);
    /* More objects than slots: the oldest one simply restarts. */
    for(int i=0;i<200;i++)frame(&all,&clock,1000000+(1442+i)*10000,24);
    assert(isfinite(F(0x1000u+0x64u)) && fabsf(F(0x1000u+0x64u)-900.f)<10.f);
    /* Original 60: bit-exact guest result. */
    g_tsfp_native_timing_active=0;W(0x4E7944u)=1;F(0x4E794Cu)=1.f;object=0x1000u;
    for(int i=0;i<100;i++) {
        const float expected=F(object+0x64u)+.05f;
        pc_object_motion_update(&all,object,PC_OBJECT_MOTION_SWING,&idle,guest);assert(F(object+0x64u)==expected);
    }
    puts("native object motion ok");return 0;
}
