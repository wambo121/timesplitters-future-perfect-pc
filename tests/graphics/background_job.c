#ifdef _WIN32
#include <windows.h>
#define PAUSE() Sleep(1)
#else
#include <unistd.h>
#define PAUSE() usleep(1000)
#endif
#include "graphics/background_job.h"
#include <stdio.h>
#include <stdlib.h>
#define CHECK(x) do{if(!(x)){fprintf(stderr,"background job line%d: %s\n",__LINE__,#x);exit(1);}}while(0)
static TsfpJob gate_job,job;static volatile int gate,runs;
static void held(void){while(!gate)PAUSE();++runs;}
static void quick(void){++runs;}
int main(void) {
    int i;
    tsfp_job_wait(&job);                              /* Nothing started yet. */
    CHECK(tsfp_job_start(&gate_job,held)==1);         /* Returns while it runs. */
    CHECK(tsfp_job_running(&gate_job) && runs==0);
    CHECK(tsfp_job_start(&gate_job,quick)==0);        /* Busy: skipped, not queued. */
    gate=1;tsfp_job_wait(&gate_job);CHECK(runs==1 && !tsfp_job_running(&gate_job));
    tsfp_job_wait(&gate_job);                         /* A second wait is harmless. */
    for(i=0;i<200;i++){CHECK(tsfp_job_start(&job,quick)==1);tsfp_job_wait(&job);CHECK(runs==i+2);}
    puts("PASS: background job start, skip, wait and reuse");return 0;
}
