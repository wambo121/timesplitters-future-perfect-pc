#ifndef TSFP_BACKGROUND_JOB_H
#define TSFP_BACKGROUND_JOB_H
/* One reusable worker slot for host work a drawing thread need not wait for.
 * All three calls belong to that one owner. The job must only touch state that
 * outlives tsfp_job_wait. Include windows.h first on Windows. */
#ifndef _WIN32
#include <pthread.h>
#endif

typedef struct TsfpJob {
    void (*work)(void);
    int started;
#ifdef _WIN32
    HANDLE thread;
    volatile LONG running;
#else
    pthread_t thread;
    int running;
#endif
} TsfpJob;

#ifdef _WIN32
static DWORD WINAPI tsfp_job_main(LPVOID context)
{
    TsfpJob *job=(TsfpJob *)context;
    job->work();InterlockedExchange(&job->running,0);return 0;
}
#else
static void *tsfp_job_main(void *context)
{
    TsfpJob *job=(TsfpJob *)context;
    job->work();__atomic_store_n(&job->running,0,__ATOMIC_RELEASE);return NULL;
}
#endif

static int tsfp_job_running(TsfpJob *job)
{
#ifdef _WIN32
    return InterlockedCompareExchange(&job->running,0,0)!=0;
#else
    return __atomic_load_n(&job->running,__ATOMIC_ACQUIRE)!=0;
#endif
}

static void tsfp_job_wait(TsfpJob *job)
{
    if(!job->started)return;
#ifdef _WIN32
    WaitForSingleObject(job->thread,INFINITE);CloseHandle(job->thread);
#else
    pthread_join(job->thread,NULL);
#endif
    job->started=0;
}

/* 1 started, 0 the previous run is still going. Without a thread the work is
 * done here, so accepting a job always means it happens. */
static int tsfp_job_start(TsfpJob *job,void (*work)(void))
{
    if(tsfp_job_running(job))return 0;
    tsfp_job_wait(job);
    job->work=work;job->running=1;
#ifdef _WIN32
    job->thread=CreateThread(NULL,0,tsfp_job_main,job,0,NULL);
    job->started=job->thread!=NULL;
#else
    job->started=pthread_create(&job->thread,NULL,tsfp_job_main,job)==0;
#endif
    if(!job->started){job->running=0;work();}
    return 1;
}
#endif
