/* Whole-tick tank update with an eased drawn pose; the guest routine is a stand-in
 * using the same fixed per-call and delta-scaled steps as US255550. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "gameplay/pc_native_tank.h"
ptrdiff_t g_xbox_mem_offset;int g_tsfp_native_timing_active;
enum {TANK=0x1000};
#define F(a) (*pc_native_tank_float(a))
#define W(a) (*(uint32_t *)pc_native_tank_float(a))
static unsigned updates;static float seen_x;
static void guest(void)
{
    if(!W(0x4E7944u))return;
    ++updates;seen_x=F(TANK+0x64u);
    F(TANK+0x64u)+=.05f;                                      /* fixed step per tick */
    F(0x51b9c8u)=fmodf(F(0x51b9c8u)+2.f*F(0x4E794Cu),360.f);  /* turret, by delta */
    F(0x51b9a4u)+=.3f*F(0x4E794Cu);F(0x51b9a4u)-=floorf(F(0x51b9a4u));
}
static void frame(PcNativeTank *s,PcNativeTiming *clock,int64_t now,int rate)
{
    PcNativeStep step=pc_native_timing_step(clock,now,1440000,rate?rate:60,0);
    if(!rate) {step.game_ticks=1;step.game_delta=1.f;}
    W(0x4E7944u)=step.game_ticks;F(0x4E794Cu)=step.game_delta;
    pc_native_tank_begin(s,TANK);pc_native_tank_run(s,TANK,guest);pc_native_tank_end(s,TANK,&step);
    assert(F(0x4E794Cu)==step.game_delta);
}
int main(int argc,char **argv)
{
    void *memory=calloc(1,0x800000);assert(memory);(void)argc;(void)argv;
    g_xbox_mem_offset=(ptrdiff_t)memory;W(0x78b594u)=3;F(0x51b9c8u)=350.f;
    PcNativeTank s={0};PcNativeTiming clock={0};
    g_tsfp_native_timing_active=1;
    float last=0.f,yaw=0.f;
    for(int i=0;i<=1440;i++) {
        frame(&s,&clock,1000000+i*10000,144);
        const float x=F(TANK+0x64u),y=F(0x51b9c8u);
        if(i>5) {
            assert(fabsf((x-last)-.05f*60.f/144.f)<.0002f);           /* even motion, every frame */
            assert(fabsf(remainderf(y-yaw,360.f)-2.f*60.f/144.f)<.002f); /* full original speed, over 360 */
            assert(F(0x51b9a4u)>=0.f && F(0x51b9a4u)<1.f);
        }
        last=x;yaw=y;
    }
    assert(updates==600u);                                    /* 10 s of whole ticks */
    assert(fabsf(seen_x-.05f*599.f)<.01f);                    /* logic never saw an eased pose */
    /* A checkpoint or network snapshot moves the tank: no slide through the level. */
    F(TANK+0x64u)=500.f;frame(&s,&clock,1000000+1441*10000,144);
    assert(fabsf(F(TANK+0x64u)-500.f)<.11f);
    /* A destroyed tank keeps exactly what the original wrote. */
    W(0x78b594u)=10;W(0x4E7944u)=0;pc_native_tank_begin(&s,TANK);F(TANK+0x64u)=0.f;
    PcNativeStep done={0};done.units_per_tick=10;done.game_phase=5;
    pc_native_tank_end(&s,TANK,&done);assert(F(TANK+0x64u)==0.f && !s.eased);
    /* Original 60: no scope, no easing, bit-exact guest result. */
    g_tsfp_native_timing_active=0;W(0x78b594u)=3;clock=(PcNativeTiming){0};
    float expected=F(TANK+0x64u);
    for(int i=0;i<100;i++) {frame(&s,&clock,i*24000,0);expected+=.05f;assert(F(TANK+0x64u)==expected);}
    puts("native tank ok");return 0;
}
