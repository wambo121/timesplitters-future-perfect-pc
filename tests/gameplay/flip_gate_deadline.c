/* Actual Arm body is extracted by test_frame_clock.py; no game assets needed. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define BOOL int
#define FALSE 0
#define TRUE 1
#define WAIT_OBJECT_0 0
#define WAIT_TIMEOUT 258
typedef long LONG;
typedef long long LONGLONG;
typedef struct { LONGLONG QuadPart; } LARGE_INTEGER;
/* 1000 units per 60-Hz vblank. The clock starts at vblank 1. */
static volatile LONG g_flip_gate_vblanks=1;
static void *g_flip_gate_event=(void *)1;
static LONGLONG g_flip_gate_last_vblank=1000,now=1000;
static int signalled=1,waits,stopped,divisor=1;
static LONGLONG (*g_flip_gate_idle)(LONGLONG,LONGLONG);
static int flip_gate_divisor(void){return divisor;}
static LONG InterlockedCompareExchange(volatile LONG *p,LONG a,LONG b)
{(void)a;(void)b;return *p;}
static void QueryPerformanceCounter(LARGE_INTEGER *p){p->QuadPart=now;}
static void ResetEvent(void *event){(void)event;signalled=0;}
/* Host work up to an absolute time, with real vblanks arriving meanwhile. */
static void advance(LONGLONG to)
{
    now=to;
    if(!stopped && now/1000>g_flip_gate_vblanks) {
        g_flip_gate_vblanks=(LONG)(now/1000);
        g_flip_gate_last_vblank=now/1000*1000;signalled=1;
    }
}
static int WaitForSingleObject(void *event,unsigned timeout)
{
    (void)event;
    if(signalled){signalled=0;return WAIT_OBJECT_0;}
    if(!timeout)return WAIT_TIMEOUT;
    if(stopped){now+=15000;return WAIT_TIMEOUT;}
    ++waits;advance((now/1000+1)*1000);signalled=0;
    return WAIT_OBJECT_0;
}
static BOOL flip_gate_lend(void){return FALSE;}
#include "arm.inc"
#define CHECK(x) do{if(!(x)){fprintf(stderr,"FAIL %d: %s (now=%lld waits=%d)\n",__LINE__,#x,now,waits);exit(1);}}while(0)
/* The title works, reads its own clock (at least one new tick) and Swaps. */
static LONG tick=1;
static LONG title_clock(void)
{
    if(g_flip_gate_vblanks==tick)advance((now/1000+1)*1000);
    LONG elapsed=g_flip_gate_vblanks-tick;
    tick=g_flip_gate_vblanks;
    return elapsed;
}
static LONG ticks;
static LONGLONG frame(int work)
{
    advance(now+work);ticks+=title_clock();advance(now+5);xbox_Nv2aFlipGateArm();
    return now;
}
int main(int argc,char **argv)
{
    if(argc>1) {
        /* Start natively: Arm has never run. A native frame observes the
           current real vblank without waiting or consuming its signal. */
        advance(1000+atoi(argv[1]));signalled=1;
        xbox_Nv2aFlipGateNativeFrame();
        CHECK(waits==0 && signalled==1 && now==1000+atoi(argv[1]));
        if(argc>2) {
            /* An original Swap in that same vblank is a second one: it waits. */
            LONG before=g_flip_gate_vblanks;
            xbox_Nv2aFlipGateArm();CHECK(waits==1 && g_flip_gate_vblanks==before+1);
            puts("PASS: native frame is counted");return 0;
        }
        /* The original clock has now waited for the next ISR. Its Swap
           must consume that real signal, not discard it for a second wait. */
        advance(2100);
        xbox_Nv2aFlipGateArm();CHECK(now==2100 && waits==0);
        advance(2200);xbox_Nv2aFlipGateArm();CHECK(now==3000 && waits==1);
        puts("PASS: native-start handoff consumes real vblank; following frame remains paced");
        return 0;
    }
    /* Initial cheap frame must wait; the original 60-Hz clock is unchanged. */
    xbox_Nv2aFlipGateArm();CHECK(now==2000 && waits==1);
    /* 18.3ms CPU frame. A real vblank arrived while working. Do not discard
       that event and add another whole tick. */
    advance(3100);
    xbox_Nv2aFlipGateArm();CHECK(now==3100 && waits==1);
    /* Following cheap frame still waits, so late recovery is not uncapping. */
    advance(3200);xbox_Nv2aFlipGateArm();CHECK(now==4000 && waits==2);
    /* No vblank means no bypass, even when the CPU frame is late. */
    stopped=1;advance(5100);signalled=0;
    LONGLONG before=now;xbox_Nv2aFlipGateArm();CHECK(now>before);
    stopped=0;advance(30000);tick=g_flip_gate_vblanks;xbox_Nv2aFlipGateArm();

    /* Steady cheap frames: exactly one tick each. */
    for(int i=0;i<4;i++)frame(600);
    LONGLONG previous=now;
    for(int i=0;i<20;i++){LONGLONG t=frame(300+i*30);CHECK(t-previous==1000);previous=t;}
    /* The recorded hitch: a frame 3 ms late, then a quicker one whose vblank
       also passed. It must not wait for a further whole tick. */
    advance(30000+now/1000*1000);xbox_Nv2aFlipGateArm();tick=g_flip_gate_vblanks;
    frame(600);previous=frame(600);
    static const int work[]={1190,850,800,860,820,900,700,600,600};
    for(unsigned i=0;i<sizeof work/sizeof *work;i++) {
        LONGLONG t=frame(work[i]);
        CHECK(t-previous<=1250);previous=t;
    }
    CHECK(previous%1000<=5); /* back on the vblank */
    /* Slightly too slow: show every finished frame without extra waiting. */
    for(int i=0;i<30;i++){LONGLONG t=frame(1200);if(i)CHECK(t-previous<=1210);previous=t;}
    /* A loading stall lets no burst of frames through afterwards. */
    frame(9000);LONG vblank=g_flip_gate_vblanks;
    for(int i=0;i<10;i++)frame(50);
    CHECK(g_flip_gate_vblanks-vblank>=10);
    /* Game time equals real vblanks whatever the frames cost. */
    frame(600);ticks=0;LONG from=tick;
    for(int i=0;i<200;i++)frame(300+(i*37)%1500);
    CHECK(ticks==tick-from && g_flip_gate_vblanks-tick<=1);
    /* Screens which Swap without the title clock stay at one per vblank. */
    vblank=g_flip_gate_vblanks;
    for(int i=0;i<10;i++){advance(now+20);xbox_Nv2aFlipGateArm();}
    CHECK(g_flip_gate_vblanks-vblank>=9);
    /* A 30-FPS cap releases at most one frame per two vblanks. */
    divisor=2;frame(100);vblank=g_flip_gate_vblanks;
    for(int i=0;i<10;i++)frame(100);
    CHECK(g_flip_gate_vblanks-vblank==20);
    puts("PASS: cheap/late frames, recovery without a lost tick, stalls, game time");
    return 0;
}
