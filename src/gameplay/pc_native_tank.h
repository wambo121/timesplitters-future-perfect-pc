#ifndef TSFP_PC_NATIVE_TANK_H
#define TSFP_PC_NATIVE_TANK_H
/* Mission 2's tank (US255550) advances only on whole 60-Hz ticks: its
 * acceleration, recoil, suspension and reload steps are fixed amounts per
 * call. Its turrets, tracks and dust however scale by the frame's fractional
 * delta, so at 144 FPS they received 0.42 of a tick for a whole one.
 * Keep the authored cadence, give a whole tick its whole duration, and ease
 * only the drawn pose between the last two ticks. The true pose returns
 * before the next update, so no logic ever reads an eased value back. */
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include "pc_native_timing.h"
extern ptrdiff_t g_xbox_mem_offset;
extern int g_tsfp_native_timing_active;
enum {PC_TANK_FIELDS=20,PC_TANK_DESTROYED=10};
typedef struct PcNativeTank {
    uint32_t tank;
    float previous[PC_TANK_FIELDS],current[PC_TANK_FIELDS],shown[PC_TANK_FIELDS];
    int eased;
} PcNativeTank;
static float *pc_native_tank_float(uint32_t address)
{return (float *)((uintptr_t)address+g_xbox_mem_offset);}
/* Wrapped fields carry their period: degrees, or one track texture length. */
static uint32_t pc_native_tank_field(uint32_t tank,unsigned i,float *period)
{
    static const uint16_t body[6]={0x64u,0x68u,0x6cu,0x70u,0xc0u,0xc8u};
    *period=0.f;
    if(i<6u) {if(i>2u)*period=360.f;return tank+body[i];}
    if(i<8u) return i==6u?0x78b578u:0x78b57cu;          /* body rock, recoil */
    if(i<10u) {*period=1.f;return 0x51b998u+(i-8u)*0x18u+0xcu;}
    const unsigned gun=(i-10u)/2u;                       /* five guns: yaw, pitch */
    if(!((i-10u)&1u))*period=360.f;
    return 0x51b9c8u+gun*0x4cu+(((i-10u)&1u)?0xcu:0u);
}
/* Put the true pose back. A field that no longer holds the eased value was
 * changed by a reload, script or network snapshot: that change wins. */
static void pc_native_tank_begin(PcNativeTank *s,uint32_t tank)
{
    float period;
    if(s->eased && s->tank==tank)
        for(unsigned i=0;i<PC_TANK_FIELDS;i++) {
            float *value=pc_native_tank_float(pc_native_tank_field(tank,i,&period));
            if(!memcmp(value,&s->shown[i],4u))*value=s->current[i];
        }
    if(s->tank!=tank)memset(s,0,sizeof *s);
    s->tank=tank;s->eased=0;
}
static void pc_native_tank_run(PcNativeTank *s,uint32_t tank,void (*original)(void))
{
    float period,*delta=pc_native_tank_float(0x4E794Cu);
    const float saved=*delta;
    const uint32_t ticks=*(const uint32_t *)pc_native_tank_float(0x4E7944u);
    const int whole=g_tsfp_native_timing_active && ticks>0u && saved>0.f;
    if(whole) {
        for(unsigned i=0;i<PC_TANK_FIELDS;i++)
            s->previous[i]=*pc_native_tank_float(pc_native_tank_field(tank,i,&period));
        *delta=(float)ticks;
    }
    original();
    if(whole)*delta=saved;
}
static void pc_native_tank_end(PcNativeTank *s,uint32_t tank,const PcNativeStep *step)
{
    float period,distance=0.f;
    if(!g_tsfp_native_timing_active || step->units_per_tick<=0 ||
       *(const uint32_t *)pc_native_tank_float(0x78b594u)==PC_TANK_DESTROYED) {s->tank=0u;return;}
    for(unsigned i=0;i<PC_TANK_FIELDS;i++) {
        const float value=*pc_native_tank_float(pc_native_tank_field(tank,i,&period));
        if(*(const uint32_t *)pc_native_tank_float(0x4E7944u)==0u && memcmp(&value,&s->current[i],4u))
            s->previous[i]=value; /* changed outside a tick: do not ease from the old place */
        s->current[i]=value;
        if(i<3u) {const float d=value-s->previous[i];distance+=d*d;}
    }
    if(!isfinite(distance) || distance>4.f) {memcpy(s->previous,s->current,sizeof s->previous);return;}
    const float phase=(float)((double)((step->game_phase+step->game_units)%step->units_per_tick)/
                              (double)step->units_per_tick);
    for(unsigned i=0;i<PC_TANK_FIELDS;i++) {
        const uint32_t address=pc_native_tank_field(tank,i,&period);
        float change=s->current[i]-s->previous[i];
        if(period>0.f)change=remainderf(change,period);
        /* Backwards from the true pose, so a full phase lands on it exactly. */
        float value=s->current[i]-change*(1.f-phase);
        if(period==1.f)value-=floorf(value);
        s->shown[i]=value;*pc_native_tank_float(address)=value;
    }
    s->eased=1;
}
#endif
