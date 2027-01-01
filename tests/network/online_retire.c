/* Leaving Online must not hold the game thread while the companion leaves its
   lobby over a slow connection; only the next Online start waits for it. */
#include <windows.h>
#include <stdint.h>
#define TSFP_NETWORK_COMPATIBILITY_HEX "00"
#include "../../src/network/pc_online.c"
static int online_sets;
HWND xbox_D3D8Window(void){return NULL;}
int pc_network_set_online(const char *config){(void)config;++online_sets;return 1;}
#define CHECK(x) do{if(!(x)){printf("failed line %d: %s\n",__LINE__,#x);return 1;}}while(0)
static HANDLE slow_companion(const char *command)
{
    char line[128];STARTUPINFOA startup={sizeof startup};PROCESS_INFORMATION process={0};
    snprintf(line,sizeof line,"%s",command);
    if(!CreateProcessA(NULL,line,NULL,NULL,FALSE,CREATE_NO_WINDOW,NULL,NULL,&startup,&process))return NULL;
    CloseHandle(process.hThread);return process.hProcess;
}
int main(int argc,char **argv)
{
    if(argc<2)return 2;
    snprintf(stop_path,sizeof stop_path,"%s.stop",argv[1]);
    companion=slow_companion("ping -n 3 127.0.0.1");CHECK(companion);
    online_menu_started=1;active_mode=PC_ONLINE_STORY;CHECK(pc_online_menu_active());
    HANDLE watched;CHECK(DuplicateHandle(GetCurrentProcess(),companion,GetCurrentProcess(),&watched,0,FALSE,DUPLICATE_SAME_ACCESS));
    ULONGLONG start=GetTickCount64();
    pc_online_disconnect();
    CHECK(GetTickCount64()-start<300);
    CHECK(WaitForSingleObject(watched,0)==WAIT_TIMEOUT); /* it may finish its own cleanup */
    CHECK(GetFileAttributesA(stop_path)!=INVALID_FILE_ATTRIBUTES);
    CHECK(!pc_online_menu_active() && pc_online_mode()==PC_ONLINE_NONE && online_sets==1);
    pc_online_disconnect(); /* repeated Back: still immediate */
    CHECK(GetTickCount64()-start<300);
    /* No support files beside this test, so the start itself is never reached. */
    online_companion_settle();
    CHECK(WaitForSingleObject(watched,0)==WAIT_OBJECT_0 && GetTickCount64()-start>1000);
    CloseHandle(watched);
    puts("online retire ok");return 0;
}
