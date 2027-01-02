#ifndef _WIN32
#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 200809L
#endif
#endif
#include "pc_report.h"
#include "pc_developer.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* Host adapter: lock, writer thread, clock and paths. Windows paths stay wide. */
#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <process.h>
typedef wchar_t ReportPath;
#define REPORT_TEXT(s) L##s
#define REPORT_FORMAT(out,size,...) _snwprintf_s(out,size,_TRUNCATE,__VA_ARGS__)
static SRWLOCK report_mutex=SRWLOCK_INIT;
static CONDITION_VARIABLE report_wake=CONDITION_VARIABLE_INIT;
static HANDLE report_thread;
static void report_lock(void) {AcquireSRWLockExclusive(&report_mutex);}
static void report_unlock(void) {ReleaseSRWLockExclusive(&report_mutex);}
static void report_signal(void) {WakeConditionVariable(&report_wake);}
static void report_wait(void) {SleepConditionVariableSRW(&report_wake,&report_mutex,INFINITE,0);}
static FILE *report_open(const ReportPath *path,const ReportPath *mode) {FILE *file=NULL;return _wfopen_s(&file,path,mode)?NULL:file;}
static void report_mkdir(const ReportPath *path) {CreateDirectoryW(path,NULL);}
static int report_rename(const ReportPath *from,const ReportPath *to) {return MoveFileW(from,to)!=0;}
static const ReportPath *report_env(void)
{
    static wchar_t value[1024];const DWORD n=GetEnvironmentVariableW(L"TSFP_REPORT_DIR",value,1024);
    return n && n<1024?value:NULL;
}
static size_t report_length(const ReportPath *s) {return wcslen(s);}
static uint32_t report_process(void) {return GetCurrentProcessId();}
static uint64_t report_monotonic(void) {return GetTickCount64();}
static uint64_t report_micros(void)
{
    LARGE_INTEGER now,frequency;QueryPerformanceCounter(&now);QueryPerformanceFrequency(&frequency);
    return (uint64_t)((double)now.QuadPart*1e6/(double)frequency.QuadPart);
}
static uint64_t report_utc(void)
{
    FILETIME now;GetSystemTimeAsFileTime(&now);
    return ((((uint64_t)now.dwHighDateTime<<32)|now.dwLowDateTime)-116444736000000000ull)/10000u;
}
static struct tm report_local(time_t seconds) {struct tm t;memset(&t,0,sizeof t);localtime_s(&t,&seconds);return t;}
#else
#include <pthread.h>
#include <sys/stat.h>
#include <unistd.h>
typedef char ReportPath;
#define REPORT_TEXT(s) s
#define REPORT_FORMAT(out,size,...) snprintf(out,size,__VA_ARGS__)
static pthread_mutex_t report_mutex=PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t report_wake=PTHREAD_COND_INITIALIZER;
static pthread_t report_thread;
static void report_lock(void) {pthread_mutex_lock(&report_mutex);}
static void report_unlock(void) {pthread_mutex_unlock(&report_mutex);}
static void report_signal(void) {pthread_cond_signal(&report_wake);}
static void report_wait(void) {pthread_cond_wait(&report_wake,&report_mutex);}
static FILE *report_open(const ReportPath *path,const ReportPath *mode) {return fopen(path,mode);}
static void report_mkdir(const ReportPath *path) {mkdir(path,0755);}
static int report_rename(const ReportPath *from,const ReportPath *to) {return rename(from,to)==0;}
static const ReportPath *report_env(void) {return getenv("TSFP_REPORT_DIR");}
static size_t report_length(const ReportPath *s) {return strlen(s);}
static uint32_t report_process(void) {return (uint32_t)getpid();}
static uint64_t report_micros(void)
{struct timespec now;clock_gettime(CLOCK_MONOTONIC,&now);return (uint64_t)now.tv_sec*1000000u+(uint64_t)now.tv_nsec/1000u;}
static uint64_t report_monotonic(void) {return report_micros()/1000u;}
static uint64_t report_utc(void)
{struct timespec now;clock_gettime(CLOCK_REALTIME,&now);return (uint64_t)now.tv_sec*1000u+(uint64_t)now.tv_nsec/1000000u;}
static struct tm report_local(time_t seconds) {struct tm t;memset(&t,0,sizeof t);localtime_r(&seconds,&t);return t;}
#endif
#ifndef PC_REPORT_NOW
#define PC_REPORT_NOW() report_monotonic()
#endif

enum { REPORT_RING=128,REPORT_OPEN=8,REPORT_SEEN=128,REPORT_EVENTS=8,REPORT_PATH=1024,REPORT_MATCH_LIMIT=50,
       REPORT_GAP=3000,REPORT_REMOTE_GAP=2000, /* the sender's limit, less network jitter */
       REPORT_BEFORE=30000,REPORT_AFTER=10000,REPORT_IMAGE_WAIT=2000,REPORT_PICKER=8000,REPORT_STALE=3000,
       REPORT_IMAGE_PIXELS=1280*720,REPORT_F8=0x77 };
enum { IMAGE_WANTED,IMAGE_READING,IMAGE_DONE };
/* A slot belongs to the callers until it has a job; the writer frees it last. */
typedef struct Report {
    uint32_t id;int local,told;unsigned category,skip;uint64_t begun,utc;
    int image;unsigned char *pixels;uint32_t width,height;double read_ms;
    char *text;int open_job,image_job,category_job,finish_job;
    int opened,imaged,failed;
    ReportPath part[REPORT_PATH];
} Report;
static Report reports[REPORT_OPEN];
static struct {uint64_t ms;char text[PC_REPORT_LINE];} report_ring[REPORT_RING];
static unsigned report_ring_next,report_ring_count;
static PcReportEvent report_events[REPORT_EVENTS];
static unsigned report_event_count;
static uint32_t report_seen[REPORT_SEEN],report_counter;
static unsigned report_seen_next;
static ReportPath report_dir[REPORT_PATH];
static int report_active,report_running,report_stopping,report_any;
static uint32_t report_match;
static uint64_t report_session_at,report_local_at,report_remote_at;
static unsigned report_local_count,report_remote_count;
static uint32_t report_skip_id;static unsigned report_skip;
static uint32_t report_picker;static uint64_t report_picker_until;
static unsigned report_digits; /* digits whose release still belongs to the picker */
static const char *report_notice;static uint64_t report_notice_until;
static int report_failure;
static volatile int report_wanted; /* lets the render thread skip the lock */

uint64_t pc_report_clock(void) {return PC_REPORT_NOW();}
static Report *report_find(uint32_t id)
{for(unsigned i=0;id && i<REPORT_OPEN;i++)if(reports[i].id==id)return &reports[i];return NULL;}
static int report_was_seen(uint32_t id)
{for(unsigned i=0;i<REPORT_SEEN;i++)if(report_seen[i]==id)return 1;return 0;}
static int report_ready(void)
{return report_active && report_dir[0] && PC_REPORT_NOW()-report_session_at<=REPORT_STALE;}

/* ---- writer thread ---- */
static int report_append(const ReportPath *folder,const char *text)
{
    ReportPath path[REPORT_PATH];
    if(REPORT_FORMAT(path,REPORT_PATH,REPORT_TEXT("%s/report.txt"),folder)<0)return 0;
    FILE *file=report_open(path,REPORT_TEXT("ab"));if(!file)return 0;
    const size_t bytes=strlen(text);int ok=fwrite(text,1,bytes,file)==bytes;
    if(fclose(file))ok=0;
    return ok;
}
static void report_store32(unsigned char *p,uint32_t value)
{for(unsigned i=0;i<4;i++)p[i]=(unsigned char)(value>>(8*i));}
/* Averages source boxes down to at most 1280x720 pixels; BMP, bottom row first. */
static int report_bmp(const ReportPath *folder,const unsigned char *pixels,uint32_t w,uint32_t h)
{
    ReportPath path[REPORT_PATH];uint32_t dw=w,dh=h;
    if(REPORT_FORMAT(path,REPORT_PATH,REPORT_TEXT("%s/screen.bmp"),folder)<0)return 0;
    if((uint64_t)w*h>REPORT_IMAGE_PIXELS) {
        const double f=sqrt((double)REPORT_IMAGE_PIXELS/((double)w*h));
        dw=(uint32_t)(w*f+1e-6);dh=(uint32_t)(h*f+1e-6);if(!dw)dw=1;if(!dh)dh=1;
    }
    const uint32_t pitch=(dw*3+3)&~3u;
    unsigned char *row=(unsigned char *)calloc(pitch,1);if(!row)return 0;
    FILE *file=report_open(path,REPORT_TEXT("wb"));if(!file){free(row);return 0;}
    unsigned char header[54]={0};header[0]='B';header[1]='M';
    report_store32(header+2,54+pitch*dh);report_store32(header+10,54);report_store32(header+14,40);
    report_store32(header+18,dw);report_store32(header+22,dh);header[26]=1;header[28]=24;
    int ok=fwrite(header,1,sizeof header,file)==sizeof header;
    for(uint32_t y=dh;ok && y--;) {
        const uint32_t y0=(uint32_t)((uint64_t)y*h/dh),y1=(uint32_t)((uint64_t)(y+1)*h/dh);
        for(uint32_t x=0;x<dw;x++) {
            const uint32_t x0=(uint32_t)((uint64_t)x*w/dw),x1=(uint32_t)((uint64_t)(x+1)*w/dw);
            uint32_t sum[3]={0},n=(x1-x0)*(y1-y0);
            for(uint32_t sy=y0;sy<y1;sy++) {
                const unsigned char *p=pixels+((size_t)sy*w+x0)*4;
                for(uint32_t sx=x0;sx<x1;sx++,p+=4){sum[0]+=p[0];sum[1]+=p[1];sum[2]+=p[2];}
            }
            row[x*3]=(unsigned char)(sum[2]/n);row[x*3+1]=(unsigned char)(sum[1]/n);row[x*3+2]=(unsigned char)(sum[0]/n);
        }
        ok=fwrite(row,1,pitch,file)==pitch;
    }
    if(fclose(file))ok=0;free(row);return ok;
}
static void report_fail(Report *r) {r->failed=1;if(r->local)report_failure=1;}
/* Called with the lock held; drops it around file work. */
static int report_work(void)
{
    for(unsigned i=0;i<REPORT_OPEN;i++) {
        Report *r=&reports[i];if(!r->id)continue;
        if(r->open_job) {
            char *text=r->text;r->text=NULL;ReportPath dir[REPORT_PATH];memcpy(dir,report_dir,sizeof dir);
            const struct tm t=report_local((time_t)(r->utc/1000u));
            int ok=text && REPORT_FORMAT(r->part,REPORT_PATH,REPORT_TEXT("%s/%04d%02d%02d-%02d%02d%02d-%03u-%08X.part"),dir,
                t.tm_year+1900,t.tm_mon+1,t.tm_mday,t.tm_hour,t.tm_min,t.tm_sec,(unsigned)(r->utc%1000u),r->id)>0;
            report_unlock();
            if(ok) {report_mkdir(dir);report_mkdir(r->part);ok=report_append(r->part,text);}
            free(text);report_lock();
            r->open_job=0;if(ok)r->opened=1;else report_fail(r);
            return 1;
        }
        if(r->image_job) {
            unsigned char *pixels=r->pixels;r->pixels=NULL;
            const uint32_t w=r->width,h=r->height;const double ms=r->read_ms;int ok=!r->failed;
            report_unlock();
            if(ok) {
                char line[128];
                if(pixels && !report_bmp(r->part,pixels,w,h))ok=0;
                if(pixels)snprintf(line,sizeof line,"[PC-REPORT] image=%ux%u\n[PC-REPORT] readback_ms=%.2f\n",w,h,ms);
                else snprintf(line,sizeof line,"[PC-REPORT] image=unavailable\n");
                if(!report_append(r->part,line))ok=0;
            }
            free(pixels);report_lock();
            r->image_job=0;if(ok)r->imaged=1;else if(!r->failed)report_fail(r);
            return 1;
        }
        if(r->category_job) {
            /* Written at once: the player may close the game right after choosing. */
            char line[64];snprintf(line,sizeof line,"[PC-REPORT] category=%u\n",r->category);int ok=!r->failed;
            report_unlock();if(ok)ok=report_append(r->part,line);report_lock();
            r->category_job=0;if(!ok && !r->failed)report_fail(r);
            return 1;
        }
        if(r->finish_job) {
            char *text=r->text;r->text=NULL;int ok=text && !r->failed;const int failed=r->failed;
            report_unlock();
            if(ok)ok=report_append(r->part,text);
            if(ok) {
                ReportPath done[REPORT_PATH];memcpy(done,r->part,sizeof done);
                done[report_length(done)-5]=0;ok=report_rename(r->part,done);
            }
            free(text);report_lock();
            if(!ok && !failed)report_fail(r);
            memset(r,0,sizeof *r);return 1;
        }
    }
    return 0;
}
static void report_writer(void)
{
    report_lock();
    for(;;) {
        if(report_work())continue;
        if(report_stopping)break;
        report_wait();
    }
    report_unlock();
}
#ifdef _WIN32
static unsigned __stdcall report_entry(void *unused)
{(void)unused;SetThreadPriority(GetCurrentThread(),THREAD_PRIORITY_BELOW_NORMAL);report_writer();return 0;}
static int report_start(void)
{report_thread=(HANDLE)_beginthreadex(NULL,0,report_entry,NULL,0,NULL);return report_thread!=NULL;}
/* A writer stuck on a dead disk must not keep the game from closing. */
static void report_join(void) {WaitForSingleObject(report_thread,3000);CloseHandle(report_thread);report_thread=NULL;}
#else
static void *report_entry(void *unused) {(void)unused;report_writer();return NULL;}
static int report_start(void) {return !pthread_create(&report_thread,NULL,report_entry,NULL);}
static void report_join(void) {pthread_join(report_thread,NULL);}
#endif
void pc_report_shutdown(void)
{
    report_lock();const int running=report_running;report_running=0;report_stopping=1;report_signal();report_unlock();
    if(running)report_join();
}

/* ---- game thread ---- */
void pc_report_session(int active,uint32_t match)
{
    report_lock();
    if(active && !report_active) {
        const ReportPath *dir=report_env();
        /* Leave room for the folder and file names. */
        if(!dir || report_length(dir)+64>=REPORT_PATH || REPORT_FORMAT(report_dir,REPORT_PATH,REPORT_TEXT("%s"),dir)<0)report_dir[0]=0;
    }
    if(active && match!=report_match){report_match=match;report_local_count=report_remote_count=0;}
    report_active=!!active;report_session_at=PC_REPORT_NOW();
    if(!active)report_picker=0;
    report_unlock();
}
void pc_report_history(const char *line,uint64_t ms)
{
    report_lock();
    if(report_dir[0]) {
        report_ring[report_ring_next].ms=ms;
        snprintf(report_ring[report_ring_next].text,PC_REPORT_LINE,"%s",line);
        report_ring_next=(report_ring_next+1)%REPORT_RING;if(report_ring_count<REPORT_RING)report_ring_count++;
    }
    report_unlock();
}
static size_t report_lines_between(char *out,size_t used,uint64_t from,uint64_t to)
{
    for(unsigned i=0;i<report_ring_count;i++) {
        const unsigned at=(report_ring_next+REPORT_RING-report_ring_count+i)%REPORT_RING;
        if(report_ring[at].ms<from || report_ring[at].ms>to)continue;
        const size_t n=strlen(report_ring[at].text);
        memcpy(out+used,report_ring[at].text,n);used+=n;out[used++]='\n';
    }
    out[used]=0;return used;
}
int pc_report_take(PcReportEvent *out)
{
    report_lock();const int any=report_event_count!=0;
    if(any) {
        *out=report_events[0];report_event_count--;
        memmove(report_events,report_events+1,report_event_count*sizeof *report_events);
    }
    report_unlock();return any;
}
int pc_report_begin(uint32_t id,int local,const char *values,uint64_t ms)
{
    report_lock();Report *r=NULL;
    for(unsigned i=0;i<REPORT_OPEN && !r;i++)if(!reports[i].id)r=&reports[i];
    const int allowed=id && report_dir[0] && r && !report_was_seen(id) &&
        (local || (report_remote_count<REPORT_MATCH_LIMIT && (!report_remote_at || ms-report_remote_at>=REPORT_REMOTE_GAP)));
    if(allowed && !report_running && !report_stopping) {
        /* The normal exit runs these handlers but never destroys the window. */
        static int registered;if(!registered)registered=!atexit(pc_report_shutdown);
        report_running=report_start();
    }
    /* Ring lines are shorter than PC_REPORT_LINE, so this always fits. */
    char *text=allowed && report_running?(char *)malloc(PC_REPORT_VALUES+256+REPORT_RING*PC_REPORT_LINE):NULL;
    if(!text) {if(local)report_failure=1;report_unlock();return 0;}
    memset(r,0,sizeof *r);r->id=id;r->local=!!local;r->begun=ms;r->utc=report_utc();
    if(report_skip_id==id){r->skip=report_skip;report_skip_id=0;}
    size_t used=(size_t)snprintf(text,256,"[PC-REPORT] v=1 id=%08X by=%s utc_ms=%llu\n",id,local?"me":"partner",(unsigned long long)r->utc);
    const size_t n=strlen(values)<PC_REPORT_VALUES?strlen(values):PC_REPORT_VALUES-1u;
    memcpy(text+used,values,n);used+=n;
    report_lines_between(text,used,ms>REPORT_BEFORE?ms-REPORT_BEFORE:0,ms);
    r->text=text;r->open_job=1;
    report_seen[report_seen_next]=id;report_seen_next=(report_seen_next+1)%REPORT_SEEN;
    if(!local){report_remote_at=ms;report_remote_count++;}
    report_wanted=1;report_any=1;report_signal();report_unlock();return 1;
}
void pc_report_category(uint32_t id,unsigned category)
{
    report_lock();Report *r=report_find(id);
    if(r && !r->category && !r->finish_job && category && category<=PC_REPORT_CATEGORIES){r->category=category;r->category_job=1;report_signal();}
    report_unlock();
}
static void report_poll(uint64_t ms)
{
    int any=0;
    for(unsigned i=0;i<REPORT_OPEN;i++) {
        Report *r=&reports[i];if(!r->id)continue;
        any=1;
        /* No frames to read, for example a minimized window. */
        if(r->image==IMAGE_WANTED && ms-r->begun>=REPORT_IMAGE_WAIT && ms>=r->begun) {r->image=IMAGE_DONE;r->image_job=1;report_signal();}
        if(r->finish_job || r->open_job || r->image!=IMAGE_DONE || ms<r->begun || ms-r->begun<REPORT_AFTER)continue;
        r->text=(char *)malloc(256+REPORT_RING*PC_REPORT_LINE);
        if(r->text) {
            size_t used=report_lines_between(r->text,0,r->begun+1,r->begun+REPORT_AFTER);
            snprintf(r->text+used,256,"%s[PC-REPORT] complete\n",r->category?"":"[PC-REPORT] category=0\n");
        }
        r->finish_job=1;report_signal();
    }
    report_any=any;
}
void pc_report_poll(uint64_t ms) {report_lock();report_poll(ms);report_unlock();}

/* ---- requests, keys ---- */
int pc_report_available(void) {report_lock();const int ready=report_ready();report_unlock();return ready;}
static uint32_t report_new_id(void)
{
    uint64_t v=report_utc()*0x9e3779b97f4a7c15ull^((uint64_t)report_process()<<32)^(++report_counter*0x632be59bd9b4e019ull);
    v^=v>>29;v*=0xbf58476d1ce4e5b9ull;v^=v>>32;return (uint32_t)v;
}
static uint32_t report_request(unsigned presents)
{
    const uint64_t now=PC_REPORT_NOW();unsigned open=0;
    for(unsigned i=0;i<REPORT_OPEN;i++)open+=reports[i].id!=0;
    if(!report_ready() || open>=REPORT_OPEN || report_event_count>=REPORT_EVENTS || report_local_count>=REPORT_MATCH_LIMIT ||
       (report_local_at && now-report_local_at<REPORT_GAP))return 0;
    uint32_t id;do id=report_new_id();while(!id || report_was_seen(id));
    report_events[report_event_count++]=(PcReportEvent){id,0};
    report_local_at=now;report_local_count++;report_picker=id;report_picker_until=0;
    report_skip_id=presents?id:0;report_skip=presents;
    return id;
}
int pc_report_request_after(unsigned presents)
{report_lock();const uint32_t id=report_request(presents);report_unlock();return id!=0;}
int pc_report_request(void) {return pc_report_request_after(0);}
/* The picker opens with the picture taken, so it never covers it. */
static int report_picker_open(void)
{
    const Report *r=report_find(report_picker);const uint64_t now=PC_REPORT_NOW();
    if(!r || r->image!=IMAGE_DONE)return 0;
    if(!report_picker_until)report_picker_until=now+REPORT_PICKER;
    if(r->failed || now>=report_picker_until){report_picker=0;return 0;}
    return 1;
}
int pc_report_key(unsigned key,int down,int repeat,int typing)
{
    int taken=0;report_lock();
    if(key==REPORT_F8 && report_ready()) {
        taken=1;
        if(down && !repeat && report_request(0) && typing)report_picker=0;
    } else if(key>='1' && key<'1'+PC_REPORT_CATEGORIES) {
        const unsigned bit=1u<<(key-'1');
        if(!down || repeat) {taken=(report_digits&bit)!=0;if(!down)report_digits&=~bit;}
        else if(!typing && report_picker_open()) {
            if(report_event_count<REPORT_EVENTS)report_events[report_event_count++]=(PcReportEvent){report_picker,key-'0'};
            report_picker=0;report_digits|=bit;taken=1;
        } else report_digits&=~bit; /* its release went missing, for example with the focus */
    }
    report_unlock();return taken;
}

/* ---- render thread ---- */
int pc_report_image_done(uint32_t id)
{report_lock();const Report *r=report_find(id);const int done=!r || r->image==IMAGE_DONE;report_unlock();return done;}
void pc_report_capture(int (*readback)(void *,uint32_t,uint32_t *,uint32_t *))
{
    if(!report_wanted || !readback)return;
    report_lock();Report *r=NULL;unsigned waiting=0;
    for(unsigned i=0;i<REPORT_OPEN;i++)if(reports[i].id && reports[i].image==IMAGE_WANTED) {waiting++;if(!r || reports[i].begun<r->begun)r=&reports[i];}
    if(!waiting)report_wanted=0;
    if(!r || r->skip) {if(r)r->skip--;report_unlock();return;}
    r->image=IMAGE_READING;report_unlock();
    uint32_t w=0,h=0;unsigned char *pixels=NULL;const uint64_t start=report_micros();
    if(!readback(NULL,0,&w,&h) && w && h && w<=8192 && h<=8192 && (uint64_t)w*h<=16u*1024u*1024u)
        pixels=(unsigned char *)malloc((size_t)w*h*4);
    if(pixels) {
        uint32_t actual_w=w,actual_h=h;
        if(readback(pixels,w*4,&actual_w,&actual_h) || actual_w!=w || actual_h!=h){free(pixels);pixels=NULL;}
    }
    const double ms=(double)(report_micros()-start)/1000.;
    report_lock();r->pixels=pixels;r->width=w;r->height=h;r->read_ms=ms;r->image=IMAGE_DONE;r->image_job=1;report_signal();report_unlock();
    if(pixels)fprintf(stderr,"[PC-REPORT] readback_ms=%.2f size=%ux%u\n",ms,w,h);
}
static void report_tell(const char *text,uint64_t until) {report_notice=text;report_notice_until=until;}
unsigned pc_report_lines(unsigned width,unsigned height,struct PcDeveloperLine *out,unsigned capacity)
{
    static const char *const rows[]={"REPORT A PROBLEM","1 Object or character","2 Scene or sound","3 Can't continue","4 Stutter or teleport","5 Other"};
    enum {ROWS=sizeof rows/sizeof *rows};
    report_lock();const uint64_t now=PC_REPORT_NOW();unsigned count=0,n=0;const char *texts[ROWS];
    /* Also runs in menus, so leaving a match cannot strand a report. */
    if(report_any)report_poll(now);
    const int picker=report_picker_open();
    for(unsigned i=0;i<REPORT_OPEN;i++) {
        Report *r=&reports[i];if(!r->id || r->told || r->image!=IMAGE_DONE)continue;
        if(!r->local){r->told=1;report_tell("Your partner reported a problem",now+3000);}
        else if(r->opened && r->imaged && report_picker!=r->id){r->told=1;report_tell("Report saved",now+2500);}
    }
    if(report_failure){report_failure=0;report_tell("Report could not be saved",now+4000);}
    if(picker)for(;n<ROWS;n++)texts[n]=rows[n];
    else if(report_notice && now<report_notice_until)texts[n++]=report_notice;
    report_unlock();
    if(!n || !out || capacity<n+1)return 0;
    const float scale=fmaxf(.75f,fminf(3.f,(float)height/720.f)),line=24.f*scale,w=fminf(300.f*scale,(float)width-20.f);
    const float h=line*n+16.f*scale,x=12.f*scale,y=((float)height-h)*.5f;
    memset(out,0,(n+1)*sizeof *out);
    out[count++]=(PcDeveloperLine){.kind=PC_DEVELOPER_BOX,.x=x,.y=y,.width=w,.height=h,.radius=6.f*scale,.color=0x090a0cd8u};
    for(unsigned i=0;i<n;i++) {
        out[count]=(PcDeveloperLine){.x=x+12.f*scale,.y=y+8.f*scale+line*i,.width=w-24.f*scale,.height=line,
            .font_px=15.f*scale,.font_weight=picker && !i?700:500,.color=picker && !i?0x80bfffffu:0xf2f2f2ffu};
        snprintf(out[count++].text,sizeof out[0].text,"%s",texts[i]);
    }
    return count;
}
