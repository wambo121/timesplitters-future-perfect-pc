/* Real report writer against a temporary folder, with a test-controlled clock. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static uint64_t test_now=100000;
#define PC_REPORT_NOW() test_now
#include "diagnostics/pc_report.c"
#ifdef _WIN32
#include <direct.h>
#define test_env(name,value) _putenv_s(name,value)
#else
#include <dirent.h>
#define test_env(name,value) ((value)[0]?setenv(name,value,1):unsetenv(name))
#endif
#define CHECK(x) do {if(!(x)){fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x);exit(1);}}while(0)
static void report_sleep(unsigned ms)
{
#ifdef _WIN32
    Sleep(ms);
#else
    struct timespec t={0,(long)ms*1000000};nanosleep(&t,NULL);
#endif
}
static int report_idle(void)
{
    int idle=1;report_lock();
    for(unsigned i=0;i<REPORT_OPEN;i++)if(reports[i].id && (reports[i].open_job || reports[i].image_job || reports[i].category_job || reports[i].finish_job))idle=0;
    report_unlock();return idle;
}
static char folder[8][600];static unsigned folders;
static void list(void)
{
    folders=0;
#ifdef _WIN32
    WIN32_FIND_DATAA d;HANDLE h=FindFirstFileA("reports/*",&d);if(h==INVALID_HANDLE_VALUE)return;
    do if(d.cFileName[0]!='.' && folders<8)snprintf(folder[folders++],sizeof folder[0],"%s",d.cFileName);while(FindNextFileA(h,&d));FindClose(h);
#else
    DIR *h=opendir("reports");if(!h)return;struct dirent *d;
    while((d=readdir(h)))if(d->d_name[0]!='.' && folders<8)snprintf(folder[folders++],sizeof folder[0],"%s",d->d_name);
    closedir(h);
#endif
}
static char text[120000];
static const char *report(unsigned i)
{
    char path[700];snprintf(path,sizeof path,"reports/%s/report.txt",folder[i]);
    FILE *f=fopen(path,"rb");CHECK(f);size_t n=fread(text,1,sizeof text-1,f);text[n]=0;fclose(f);return text;
}
static unsigned bmp_w,bmp_h;static unsigned char bmp[1280*720*3+4096];
static int image(unsigned i)
{
    char path[700];snprintf(path,sizeof path,"reports/%s/screen.bmp",folder[i]);
    FILE *f=fopen(path,"rb");if(!f)return 0;size_t n=fread(bmp,1,sizeof bmp,f);fclose(f);CHECK(n>54);
    bmp_w=bmp[18]|bmp[19]<<8;bmp_h=bmp[22]|bmp[23]<<8;return 1;
}
static void settle(void) {for(unsigned i=0;i<2000 && !report_idle();i++)report_sleep(5);CHECK(report_idle());}
static void tick(uint64_t ms) {test_now+=ms;pc_report_session(1,77);pc_report_poll(test_now);}
static unsigned read_w=2,read_h=2,queries,reads;static int read_result;
static int readback(void *data,uint32_t pitch,uint32_t *w,uint32_t *h)
{
    *w=read_w;*h=read_h;
    if(!data){queries++;return read_result;}
    reads++;for(uint32_t y=0;y<read_h;y++)for(uint32_t x=0;x<read_w;x++) {
        unsigned char *p=(unsigned char *)data+y*pitch+x*4;
        p[0]=y<read_h/2?255:0;p[1]=0;p[2]=y<read_h/2?0:255;p[3]=255; /* red above blue */
    }
    return read_result;
}
static PcDeveloperLine lines[64];
static int shown(const char *s)
{unsigned n=pc_report_lines(1280,720,lines,64);for(unsigned i=0;i<n;i++)if(strstr(lines[i].text,s))return 1;return 0;}
/* The game thread's part: take the request, save the values. */
static uint32_t begin_taken(void)
{
    PcReportEvent e;CHECK(pc_report_take(&e) && e.id && !e.category);
    CHECK(pc_report_begin(e.id,1,"[PC-REPORT] values\n",test_now));return e.id;
}
/* Frames go on while the writer works. */
static void finish(void) {tick(11000);settle();tick(1);settle();}
enum {F8=0x77};
int main(int argc,char **argv)
{
    CHECK(argc==2);const char *t=argv[1];
    test_env("TSFP_REPORT_DIR","reports");
    if(!strcmp(t,"inactive")) {
        CHECK(!pc_report_request());CHECK(!pc_report_key(F8,1,0,0));
        test_env("TSFP_REPORT_DIR","");pc_report_session(1,5);CHECK(!pc_report_request() && !pc_report_key(F8,1,0,0));
        pc_report_session(0,5);test_env("TSFP_REPORT_DIR","reports");pc_report_session(1,5);CHECK(pc_report_available() && pc_report_request());
        pc_report_session(0,5);CHECK(!pc_report_available() && !pc_report_key(F8,1,0,0));
        pc_report_session(1,5);test_now+=5000;CHECK(!pc_report_available()); /* no game frame any more */
        return 0;
    }
    pc_report_session(1,77);
    if(!strcmp(t,"limits")) {
        CHECK(pc_report_request());begin_taken();tick(2999);CHECK(!pc_report_request());tick(1);
        for(unsigned i=1;i<50;i++) {CHECK(pc_report_request());begin_taken();tick(3000);pc_report_capture(readback);settle();}
        CHECK(!pc_report_request());pc_report_session(1,78);CHECK(pc_report_request());
    } else if(!strcmp(t,"history")) {
        const uint64_t at=200000;char line[32];const int offsets[]={-31000,-29000,0,9000,11000};
        for(unsigned i=0;i<5;i++) {
            test_now=at+offsets[i];pc_report_session(1,77);
            if(!offsets[i]) {CHECK(pc_report_begin(9,0,"[PC-REPORT] values\n",test_now));continue;}
            snprintf(line,sizeof line,"[PC-STORY-REC] n=%d",offsets[i]);pc_report_history(line,test_now);pc_report_poll(test_now);
        }
        settle();pc_report_poll(test_now);settle();list();CHECK(folders==1 && !strstr(folder[0],".part") && strlen(folder[0])==28 && strstr(folder[0],"-00000009"));report(0);
        CHECK(!strstr(text,"=-31000") && strstr(text,"=-29000") && strstr(text,"=9000") && !strstr(text,"=11000"));
        for(const char *p=text;*p;) {CHECK(!strncmp(p,"[PC-REPORT]",11) || !strncmp(p,"[PC-STORY-REC]",14));p=strchr(p,'\n');CHECK(p);p++;}
    } else if(!strcmp(t,"duplicate")) {
        CHECK(!pc_report_begin(0,0,"",test_now));
        CHECK(pc_report_begin(5,0,"",test_now));CHECK(!pc_report_begin(5,0,"",test_now));finish();
        CHECK(!pc_report_begin(5,0,"",test_now));settle();list();CHECK(folders==1);
    } else if(!strcmp(t,"flood")) {
        for(unsigned i=1;i<=100;i++) {test_now+=10;pc_report_begin(i,0,"",test_now);}
        settle();list();CHECK(folders==1);CHECK(pc_report_request()); /* own reports stay possible */
    } else if(!strcmp(t,"category")) {
        CHECK(pc_report_begin(5,0,"",test_now));pc_report_category(5,4);pc_report_category(5,0);pc_report_category(5,6);pc_report_category(6,2);
        settle();list();CHECK(folders==1 && strstr(report(0),"category=4\n")); /* at once, not after 10 s */
        finish();list();CHECK(folders==1 && strstr(report(0),"category=4\n") && !strstr(strstr(text,"category=")+1,"category="));
    } else if(!strcmp(t,"write_failure")) {
        FILE *f=fopen("blocked","wb");CHECK(f);fclose(f);pc_report_session(0,77);test_env("TSFP_REPORT_DIR","blocked");pc_report_session(1,77);
        CHECK(pc_report_key(F8,1,0,0));begin_taken();pc_report_capture(readback);settle();
        CHECK(shown("Report could not be saved") && !shown("Report saved"));
        for(unsigned i=0;i<30;i++) {tick(500);CHECK(!shown("Report saved"));}
    } else if(!strcmp(t,"shutdown")) {
        CHECK(pc_report_begin(5,0,"[PC-REPORT] values\n",test_now));pc_report_capture(readback);tick(2000);pc_report_category(5,3);pc_report_shutdown();
        list();CHECK(folders==1 && strstr(folder[0],".part") && strstr(report(0),"values\n") && strstr(text,"category=3\n") && image(0));
        CHECK(!pc_report_begin(6,0,"",test_now)); /* no second writer */
    } else if(!strcmp(t,"exit")) {
        /* Closing the window runs the exit handlers and ends the process; no WM_DESTROY. */
        CHECK(pc_report_begin(5,0,"[PC-REPORT] values\n",test_now));pc_report_capture(readback);pc_report_category(5,3);
#ifdef _WIN32
        _cexit();TerminateProcess(GetCurrentProcess(),0);
#endif
        exit(0);
    } else if(!strcmp(t,"session_end")) {
        /* Leaving the match must not lose or delay a report. */
        CHECK(pc_report_begin(5,0,"[PC-REPORT] values\n",test_now));pc_report_session(0,77);test_now+=11000;
        for(unsigned i=0;i<2;i++) {pc_report_lines(1280,720,lines,64);settle();}list();CHECK(folders==1 && !strstr(folder[0],".part"));
    } else if(!strcmp(t,"idle")) {
        pc_report_capture(readback);CHECK(!queries && !reads);
    } else if(!strcmp(t,"one_frame")) {
        CHECK(pc_report_begin(5,0,"",test_now));CHECK(!pc_report_image_done(5));
        for(unsigned i=0;i<5;i++)pc_report_capture(readback);
        CHECK(reads==1 && pc_report_image_done(5));finish();list();CHECK(image(0) && bmp_w==2 && bmp_h==2);
        CHECK(bmp[54]==255 && bmp[56]==0 && bmp[62]==0 && bmp[64]==255); /* bottom blue, top red, BGR */
        CHECK(strstr(report(0),"image=2x2\n"));
    } else if(!strcmp(t,"scale")) {
        const unsigned sizes[][4]={{2560,1440,1280,720},{1024,768,1024,768},{3440,1440,0,0}};
        for(unsigned i=0;i<3;i++) {
            read_w=sizes[i][0];read_h=sizes[i][1];CHECK(pc_report_begin(5+i,0,"",test_now));pc_report_capture(readback);settle();
            list();unsigned at=0;char id[16];snprintf(id,sizeof id,"-%08X",5+i);while(at<folders && !strstr(folder[at],id))at++;
            CHECK(at<folders && image(at));
            if(sizes[i][2])CHECK(bmp_w==sizes[i][2] && bmp_h==sizes[i][3]);
            else CHECK(bmp_w*bmp_h<=1280u*720u && bmp_w>1400 && abs((int)(bmp_w*1440)-(int)(bmp_h*3440))<3440*2);
            CHECK(bmp[54]==255 && bmp[56]==0);tick(3000);
        }
    } else if(!strcmp(t,"unavailable")) {
        read_result=-1;CHECK(pc_report_begin(5,0,"[PC-REPORT] values\n",test_now));pc_report_capture(readback);CHECK(pc_report_image_done(5));
        tick(3000);read_result=0;read_w=9000;CHECK(pc_report_begin(6,0,"[PC-REPORT] values\n",test_now));pc_report_capture(readback);CHECK(!reads && pc_report_image_done(6));
        tick(3000);CHECK(pc_report_begin(7,0,"[PC-REPORT] values\n",test_now));tick(1999);CHECK(!pc_report_image_done(7));tick(1);CHECK(pc_report_image_done(7)); /* minimized: no frames */
        read_w=2;pc_report_capture(readback);CHECK(!reads);
        finish();list();CHECK(folders==3);for(unsigned i=0;i<3;i++)CHECK(strstr(report(i),"image=unavailable\n") && strstr(text,"values\n") && !image(i));
    } else if(!strcmp(t,"f8")) {
        PcReportEvent e;CHECK(pc_report_key(F8,1,0,0) && pc_report_key(F8,1,1,0) && pc_report_key(F8,0,0,0));
        CHECK(pc_report_take(&e) && e.id && !e.category && !pc_report_take(&e));
        tick(4000);CHECK(pc_report_key(F8,1,1,0) && !pc_report_take(&e)); /* repeat only */
        pc_report_session(0,77);CHECK(!pc_report_key(F8,1,0,0));
    } else if(!strcmp(t,"digits")) {
        CHECK(!pc_report_key('1',1,0,0));CHECK(pc_report_key(F8,1,0,0));const uint32_t id=begin_taken();
        CHECK(!shown("REPORT A PROBLEM") && !pc_report_key('1',1,0,0)); /* not before the image */
        pc_report_capture(readback);CHECK(shown("REPORT A PROBLEM") && shown("1 Object or character") && shown("2 Scene or sound") && shown("3 Can't continue") && shown("4 Stutter or teleport") && shown("5 Other"));
        CHECK(!pc_report_key('6',1,0,0) && !pc_report_key('W',1,0,0));
        CHECK(pc_report_key('2',1,0,0) && pc_report_key('2',1,1,0) && pc_report_key('2',0,0,0));
        PcReportEvent e;CHECK(pc_report_take(&e) && e.id==id && e.category==2 && !pc_report_take(&e));
        CHECK(!shown("REPORT A PROBLEM") && !pc_report_key('1',1,0,0) && !pc_report_key('1',0,0,0));
        tick(3000);CHECK(pc_report_key(F8,1,0,0));begin_taken();pc_report_capture(readback);CHECK(shown("REPORT A PROBLEM"));
        tick(7900);CHECK(shown("REPORT A PROBLEM"));tick(200);CHECK(!shown("REPORT A PROBLEM") && !pc_report_key('1',1,0,0));
    } else if(!strcmp(t,"held_digit")) {
        CHECK(pc_report_key(F8,1,0,0));begin_taken();CHECK(!pc_report_key('4',1,0,0)); /* held before the picker opens */
        pc_report_capture(readback);CHECK(shown("REPORT A PROBLEM"));
        PcReportEvent e;CHECK(!pc_report_key('4',1,1,0) && !pc_report_key('4',0,0,0) && !pc_report_take(&e));
        CHECK(pc_report_key('3',1,0,0));CHECK(pc_report_take(&e) && e.category==3);CHECK(!shown("REPORT A PROBLEM"));
        CHECK(pc_report_key('3',1,1,0) && pc_report_key('3',0,0,0));CHECK(!pc_report_key('3',1,0,0) && !pc_report_key('3',0,0,0));
    } else if(!strcmp(t,"typing")) {
        CHECK(pc_report_key(F8,1,0,1));begin_taken();pc_report_capture(readback);CHECK(!shown("REPORT A PROBLEM") && !pc_report_key('1',1,0,1));
        finish();list();CHECK(folders==1);
        tick(3000);CHECK(pc_report_key(F8,1,0,0));begin_taken();pc_report_capture(readback);CHECK(shown("REPORT A PROBLEM") && !pc_report_key('1',1,0,1)); /* chat opened later */
    } else if(!strcmp(t,"partner")) {
        CHECK(pc_report_begin(5,0,"",test_now));CHECK(!shown("partner"));pc_report_capture(readback);
        CHECK(shown("Your partner reported a problem") && !shown("REPORT A PROBLEM") && !pc_report_key('1',1,0,0));
        settle();CHECK(!shown("Report saved"));tick(5000);CHECK(!shown("partner"));
    } else if(!strcmp(t,"saved_text")) {
        CHECK(pc_report_key(F8,1,0,0));const uint32_t id=begin_taken();pc_report_capture(readback);CHECK(pc_report_key('5',1,0,0));
        PcReportEvent e;CHECK(pc_report_take(&e));pc_report_category(id,e.category);settle();CHECK(shown("Report saved"));
        tick(5000);CHECK(!shown("Report saved"));finish();list();CHECK(folders==1 && strstr(report(0),"category=5\n"));
    } else if(!strcmp(t,"menu_button")) {
        /* The menu needs to leave the screen before the picture is taken. */
        CHECK(pc_report_request_after(3));begin_taken();
        for(unsigned i=0;i<3;i++) {pc_report_capture(readback);CHECK(!reads);}
        pc_report_capture(readback);CHECK(reads==1);
    } else CHECK(!"unknown test");
    pc_report_shutdown();printf("PASS %s\n",t);return 0;
}
