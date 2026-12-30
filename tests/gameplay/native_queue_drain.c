/* A FIFO display fed by the native pacing clock, simulated in nanoseconds. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include "gameplay/pc_native_clock.h"
enum {IMAGES=2};
static double run(double refresh,int rate,int drain,double *worst_step,double *fps)
{
    const double period=1e9/refresh;PcNativeClock c={0};PcNativeQueue q={0};
    double shown[IMAGES]={0},now=1e6,previous=0,latency=0,worst=0,last_shown=0;int64_t samples=0;
    pc_native_clock_reset(&c,(int64_t)now,1000000000,rate);
    const int frames=rate*120;double start=now;uint64_t blocked=0;
    for(int i=0;i<frames;i++) {
        if(now<pc_native_clock_due(&c))now=(double)pc_native_clock_due(&c);
        c.slot++;pc_native_clock_catch_up(&c,(int64_t)now);
        if(i>rate*10 && now-previous>worst)worst=now-previous;
        previous=now;double sampled=now;
        now+=2e6;                                    /* simulate and draw */
        double ready=now,free_at=shown[i%IMAGES];    /* an image returns when it leaves the queue */
        if(free_at>now)now=free_at;
        blocked=(uint64_t)(now-ready);
        double vblank=(double)((int64_t)(now/period)+1)*period;
        if(vblank<=last_shown+period/2)vblank=last_shown+period;
        last_shown=vblank;shown[i%IMAGES]=vblank;
        if(i>rate*60) {latency+=vblank-sampled;samples++;}
        if(drain)pc_native_clock_drain(&c,&q,1,blocked);
    }
    *worst_step=worst/1e6;*fps=frames/((now-start)/1e9);return latency/samples/1e6;
}
int main(void)
{
    double step,fps,before,after;
    before=run(143.98,144,0,&step,&fps);after=run(143.98,144,1,&step,&fps);
    printf("143.98 Hz: %.2f -> %.2f ms, worst step %.2f, fps %.2f\n",before,after,step,fps);
    assert(after<before-3. && fps>143.5 && step<8.);
    after=run(144.02,144,1,&step,&fps);
    printf("144.02 Hz: %.2f ms, worst step %.2f, fps %.2f\n",after,step,fps);assert(step<8.2 && fps>143.5);
    after=run(60.,144,1,&step,&fps);                 /* slower display: stay at its rate */
    printf("60 Hz: %.2f ms, fps %.2f\n",after,fps);assert(fps>59.);
    PcNativeClock c={0};PcNativeQueue q={0};pc_native_clock_reset(&c,0,1000000,144);
    for(int i=0;i<200;i++)pc_native_clock_drain(&c,&q,0,9000000u);
    assert(c.epoch==0 && !q.draining);puts("queue drain ok");return 0;
}
