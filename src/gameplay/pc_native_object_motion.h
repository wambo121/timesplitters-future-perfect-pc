#ifndef TSFP_PC_NATIVE_OBJECT_MOTION_H
#define TSFP_PC_NATIVE_OBJECT_MOTION_H
/* Objects whose original update moves only on whole 60-Hz ticks: mission 10's
 * flying machines (US18DF30) and mission 8's swinging scenery (US20D810).
 * Like the mission 2 tank, the flyer also scales springs by the frame's
 * fractional delta although it only runs on ticks. Give a tick its whole
 * duration and ease only the drawn pose; the true pose returns before the
 * object's next update. */
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include "pc_native_timing.h"
extern ptrdiff_t g_xbox_mem_offset;
extern int g_tsfp_native_timing_active;
enum {PC_OBJECT_MOTION_FIELDS=7,PC_OBJECT_MOTION_SLOTS=16};
enum {PC_OBJECT_MOTION_FLYER,PC_OBJECT_MOTION_SWING};
typedef struct PcObjectMotion {
    uint32_t object,used;
    float previous[PC_OBJECT_MOTION_FIELDS],current[PC_OBJECT_MOTION_FIELDS],shown[PC_OBJECT_MOTION_FIELDS];
    int eased,ready;
} PcObjectMotion;
typedef struct PcObjectMotions {PcObjectMotion slot[PC_OBJECT_MOTION_SLOTS];uint32_t clock;} PcObjectMotions;
static float *pc_object_motion_float(uint32_t address)
{return (float *)((uintptr_t)address+g_xbox_mem_offset);}
static unsigned pc_object_motion_fields(int kind) {return kind==PC_OBJECT_MOTION_SWING?7u:6u;}
static float *pc_object_motion_field(uint32_t object,unsigned i,float *period)
{
    /* Position, three angles in degrees, and the swing angle in radians. */
    static const uint16_t offset[PC_OBJECT_MOTION_FIELDS]={0x64u,0x68u,0x6cu,0x70u,0xc0u,0xc8u,0x1a4u};
    *period=i>2u && i<6u?360.f:0.f;
    return pc_object_motion_float(object+offset[i]);
}
static PcObjectMotion *pc_object_motion_slot(PcObjectMotions *all,uint32_t object)
{
    PcObjectMotion *oldest=&all->slot[0];
    ++all->clock;
    for(unsigned i=0;i<PC_OBJECT_MOTION_SLOTS;i++) {
        PcObjectMotion *s=&all->slot[i];
        if(s->object==object) {s->used=all->clock;return s;}
        if(all->clock-s->used>all->clock-oldest->used)oldest=s;
    }
    memset(oldest,0,sizeof *oldest);oldest->object=object;oldest->used=all->clock;
    return oldest;
}
static void pc_object_motion_update(PcObjectMotions *all,uint32_t object,int kind,
                                    const PcNativeStep *step,void (*original)(void))
{
    const unsigned fields=pc_object_motion_fields(kind);
    float period,distance=0.f,*delta=pc_object_motion_float(0x4E794Cu);
    const float saved=*delta;
    const uint32_t ticks=*(const uint32_t *)pc_object_motion_float(0x4E7944u);
    PcObjectMotion *s;
    if(!g_tsfp_native_timing_active || step->units_per_tick<=0) {
        if(all->clock)memset(all,0,sizeof *all);
        original();return;
    }
    s=pc_object_motion_slot(all,object);
    /* A field that no longer holds the eased value was moved by a script,
     * reload or network snapshot: that change wins. */
    for(unsigned i=0;i<fields;i++) {
        float *value=pc_object_motion_field(object,i,&period);
        if(s->eased && !memcmp(value,&s->shown[i],4u))*value=s->current[i];
        else if(s->eased)s->ready=0;
        if(ticks)s->previous[i]=*value;
    }
    s->eased=0;
    if(ticks && saved>0.f)*delta=(float)ticks;
    original();
    *delta=saved;
    for(unsigned i=0;i<fields;i++) {
        const float value=*pc_object_motion_field(object,i,&period);
        if(!ticks && memcmp(&value,&s->current[i],4u))s->ready=0;
        s->current[i]=value;
        if(i<3u) {const float d=value-s->previous[i];distance+=d*d;}
    }
    if(ticks)s->ready=isfinite(distance) && distance<=4.f;
    if(!s->ready)return; /* new place: show it at once, never slide there */
    const float phase=(float)((double)((step->game_phase+step->game_units)%step->units_per_tick)/
                              (double)step->units_per_tick);
    for(unsigned i=0;i<fields;i++) {
        float *address=pc_object_motion_field(object,i,&period);
        float change=s->current[i]-s->previous[i];
        if(period>0.f)change=remainderf(change,period);
        s->shown[i]=s->current[i]-change*(1.f-phase);
        *address=s->shown[i];
    }
    s->eased=1;
}
#endif
