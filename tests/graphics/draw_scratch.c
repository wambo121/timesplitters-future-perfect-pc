/* Per-draw staging slots: reuse, growth, separation, clearing, failure, threads. */
#define CHECK(x) do { if(!(x)) { fprintf(stderr,"FAIL: %s\n",#x); exit(3); } } while(0)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#endif
static unsigned allocations, releases, fail_alloc;
static void *counted_malloc(size_t n) { allocations++;return fail_alloc ? NULL : malloc(n); }
static void counted_free(void *p) { if(p)releases++;free(p); }
#define malloc counted_malloc
#define free counted_free
#include "graphics/draw_scratch.h"
#undef malloc
#undef free
#ifdef _WIN32
static void *other;
static DWORD WINAPI worker(void *unused) { (void)unused;other=d3d8_draw_scratch(D3D8_DRAW_LIST,8,2,1);return other==NULL; }
#endif
int main(void) {
    unsigned char *a=d3d8_draw_scratch(D3D8_DRAW_EXPAND,10,32,1);
    CHECK(a && allocations==1);
    for(int i=0;i<320;i++)CHECK(!a[i]);
    memset(a,0xa5,320);
    unsigned char *b=d3d8_draw_scratch(D3D8_DRAW_GATHER,10,32,0);
    CHECK(b && b!=a && allocations==2);memset(b,0x5a,320);
    for(int i=0;i<320;i++)CHECK(a[i]==0xa5);
    /* Ordinary draws reuse the slot and see no stale vertex bytes. */
    CHECK(d3d8_draw_scratch(D3D8_DRAW_EXPAND,100,32,1)==a && allocations==2);
    for(int i=0;i<3200;i++)CHECK(!a[i]);
    /* A failed growth keeps the old slot usable. */
    fail_alloc=1;CHECK(!d3d8_draw_scratch(D3D8_DRAW_EXPAND,5000,32,1));fail_alloc=0;
    CHECK(d3d8_draw_scratch(D3D8_DRAW_EXPAND,128,32,0)==a && !releases);
    a=d3d8_draw_scratch(D3D8_DRAW_EXPAND,65536,256,1);CHECK(a && releases==1);
    a[65536u*256u-1u]=1;
    CHECK(!d3d8_draw_scratch(D3D8_DRAW_LOOP,0,4,0) && !d3d8_draw_scratch(D3D8_DRAW_LOOP,4,0,0));
    CHECK(!d3d8_draw_scratch(D3D8_DRAW_LOOP,SIZE_MAX/2,4,0));
#ifdef _WIN32
    void *mine=d3d8_draw_scratch(D3D8_DRAW_LIST,8,2,0);HANDLE thread=CreateThread(NULL,0,worker,NULL,0,NULL);
    CHECK(thread && WaitForSingleObject(thread,5000)==WAIT_OBJECT_0 && other && other!=mine);CloseHandle(thread);
#endif
    puts("PASS: slot reuse, growth, separation, clearing, failure, overflow and thread isolation");
    return 0;
}
