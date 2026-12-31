/* Production host controls against isolated guest RAM and original spies. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include "pc_online.h"
#include "pc_developer.h"
static PcDeveloperShared developer_shared={1000u,1u,0u,0u},developer_applied;
static unsigned developer_applications;
void pc_developer_shared_get(PcDeveloperShared *out){*out=developer_shared;}
void pc_developer_shared_apply(const PcDeveloperShared *v){developer_applied=*v;++developer_applications;}
#include "pc_character_pose.h"
#ifdef TSFP_NATIVE_DISPLAY
#undef _WIN32
#elif !defined(_WIN32)
#define _WIN32 1
#endif
#define CHECK(x) do {if(!(x)){fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x);exit(1);}}while(0)
#ifdef _WIN32
#include "pc_network_bots_state.h"
static unsigned bomb_shakes,barricade_meshes,rally_moves;
void sub_000D2DE0(void);
void sub_000A6F90(void);
static uint32_t memory[0x800000/4],g_esp,g_eax,g_ebx,g_ecx,g_edx,g_esi;
static uintptr_t g_xbox_mem_offset;
#include "gameplay/pc_native_timing.h"
int g_tsfp_native_timing_active;PcNativeStep g_tsfp_native_step;
#define WORD_AT(a) (*(uint32_t *)((uintptr_t)(a)+g_xbox_mem_offset))
typedef struct GuestRegisters {uint32_t sp,ax,bx,cx,dx;} GuestRegisters;
static void save_registers(GuestRegisters *r){*r=(GuestRegisters){g_esp,g_eax,g_ebx,g_ecx,g_edx};}
static void restore_registers(const GuestRegisters *r){g_esp=r->sp;g_eax=r->ax;g_ebx=r->bx;g_ecx=r->cx;g_edx=r->dx;}
static int guest_writable(uint32_t p,size_t n){return p>=0x1000 && p<sizeof memory && n<=sizeof memory-p;}
static PcOnlineMode online_mode=PC_ONLINE_STORY;
static uint32_t story_lobby_mission;
PcOnlineMode pc_online_mode(void){return online_mode;}
static int allocation_ok=1;
static uint32_t xbox_HeapAlloc(uint32_t n,uint32_t align)
{CHECK((n==32 || n==64 || n==96 || n==128 || n==144) && align==4);return allocation_ok?(n==32?0x140000:n<=96?0x8000:n==128?0x8200:0x8100):0;}
static uint32_t next_parent,next_menu,ticks,selectors;
static uint32_t header_mission,header_fallback;
void sub_00197890(void){++header_fallback;g_esp+=4;}
void sub_002CA9F0(void){CHECK(WORD_AT(WORD_AT(g_esp+4)+4)==0x5238c0);header_mission=WORD_AT(WORD_AT(g_esp+8)+0x14);g_esp+=4;}
static volatile unsigned marker;
static unsigned difficulty_rows,finalized,highlighted;
static unsigned difficulty_draws;
void sub_002CAD80(void)
{CHECK(WORD_AT(0x78ad48)==12 && WORD_AT(0x5236c4)==2);++difficulty_draws;g_esp+=4;}
static unsigned story_factories,story_broadcasts,story_generation;
static int factory_intro;
static int factory_reward_go,reward_wait_build;
static unsigned reward_wait_rows,reward_wait_panels,reward_count,reward_refreshes,reward_records;
static unsigned replica_spawns,context_spawns_owner,view_steps;
static unsigned context_spawns,ready_calls;
void sub_000D2CE0(void){marker=82;}
void sub_0015BCC0_gen(void){marker=83;}
void sub_0020D810_gen(void){}
static unsigned retired_bodies;
static unsigned pad_fallbacks,player_asset_calls;
void sub_000622D0(void){marker=203;}
void sub_000D7780(void){marker=200;}
void sub_000CF060_gen(void){marker=16;}
void sub_0009A420_gen(void){marker=27;}
void sub_0025EE60(void){marker=31;}
static unsigned story_checkpoint;
static unsigned objective_popups;
void sub_00227430(void){marker=32;}
static unsigned restart_calls,restart_rows;
static unsigned checkpoint_captures,checkpoint_extras,checkpoint_restores,checkpoint_extra_restores;
static unsigned checkpoint_inventory_restores;
static int checkpoint_final_restore;
void pc_story_network_checkpoint_capture(void (*original)(void));
static void checkpoint_capture_original(void)
{
    const uint32_t bit=1u<<WORD_AT(g_esp+4),bookmarks=WORD_AT(0x75f5d0);
    WORD_AT(bookmarks+4)|=bit;WORD_AT(bookmarks+0x238+4)|=bit;
    ++checkpoint_captures;g_esp+=4;
}
/* Original world serializers and section loader used by the Story adapters. */
void sub_0006A850(void){marker=901;}void sub_0006B8B0(void){marker=902;}void sub_0006BA10(void){marker=903;}
void sub_00227C90(void){marker=904;}void sub_00227D60(void){marker=905;}void sub_00234320(void){marker=906;}
void sub_00237500(void){marker=907;}void sub_000618C0(void){marker=908;}void sub_00061E90(void){marker=909;}
void sub_0009A510(void){marker=910;}void sub_0023EF90(void){marker=911;}void sub_0025C440(void){marker=912;}
void sub_0025C5C0(void){marker=913;}
static unsigned section_loads,section_moves,section_moved_slot,section_original,world_saves,world_restores;
static void section_original_call(void){++section_original;g_esp+=4;}
static unsigned section_requests,section_refused,board_calls;
void sub_0017CF30(void){marker=0x17cf;}
static void board_original_call(void){WORD_AT(WORD_AT(WORD_AT(g_esp+4)+0x7c)+0x70+WORD_AT(g_esp+12)*0x34)=WORD_AT(WORD_AT(g_esp+8)+0x2c);g_esp+=4;}
static void section_request_call(void){++section_requests;if(WORD_AT(0x7de458)&0x200) ++section_refused;else WORD_AT(0x7de314)=WORD_AT(g_esp+4);g_esp+=4;}
void sub_0025EF80(void){pc_story_network_checkpoint_capture(checkpoint_capture_original);}
void sub_0025EAD0(void){marker=33;}void sub_0025EC70(void){marker=34;}
void sub_000FFDA0(void){marker=35;}void sub_000FFE40(void){marker=36;}
void sub_000D1EC0(void){marker=137;}
void sub_000D2DE0(void){marker=138;}
void sub_000A5CE0(void){marker=139;}
void sub_000A6F90(void){marker=139;}
void sub_000EFBD0(void){marker=37;}void sub_00101660(void){marker=38;}
void sub_000FF420(void){marker=39;}void sub_000FF490(void){marker=40;}
void sub_000FF200(void){marker=41;}
void sub_000C6100(void){marker=42;}void sub_000D4B00(void){marker=43;}
void sub_000D4BE0(void){marker=44;}
void sub_00164C40(void){marker=46;}void sub_001CB260(void){marker=47;}
void sub_000CC170(void){marker=48;}void sub_000C9C90(void){marker=49;}
static unsigned feed_starts,feed_stops;
void sub_001B67E0(void){marker=50;}
void sub_001128C0(void){marker=51;}void sub_00080F20(void){marker=52;}
static unsigned blood_decals;
static unsigned ammo_loaded,world_removed;
static unsigned dialogue_plays,dialogue_lips;
static unsigned cine_begins,cine_ends;
static int story_barrel_scope(void);
static unsigned effect_barrels;
static unsigned effect_emitters,effect_blasts,effect_trails,effect_moves,effect_deletes;
static void checkpoint_restore_original(void)
{CHECK(WORD_AT(0x7b0c7c)==WORD_AT(0x7b0c48));++checkpoint_restores;g_esp+=4;}
static void restart_original(void){++restart_calls;g_eax=73;g_esp+=4;}
void sub_000653B0(void){restart_original();}
void sub_00359EB0(void){CHECK(0);}
void sub_003544B0(void){marker=77;g_esp+=4;}
void sub_003535C0(void){marker=80;g_esp+=4;}
void sub_0003D7B0(void){marker=9;} void sub_00040F00(void){marker=10;}
void sub_00041DC0(void){marker=11;} void sub_0003FA10(void){marker=12;}
void sub_0003F8D0(void){marker=14;} void sub_0003FCF0(void){marker=15;}
void sub_00154FE0(void){marker=13;} void sub_00198E20(void){g_esp+=4;}
static unsigned briefing_draws,status_draws;
void sub_00065940(void){marker=7;}
void sub_002EB0A0(void){marker=61;g_esp+=4;}
void pc_story_network_result_action(void (*original)(void),unsigned action);
void sub_00065470_gen(void){marker=62;g_esp+=4;}
void sub_002EBE60(void){marker=76;g_esp+=4;}
void sub_00065420(void){marker=74;g_esp+=4;}
void sub_001CC360(void){marker=75;g_esp+=4;}
static unsigned leave_disconnects,lobby_return_dispatches,lobby_return_resets;
void pc_online_disconnect(void){++leave_disconnects;online_mode=PC_ONLINE_NONE;}

void sub_002EAF60_gen(void){marker=84;g_esp+=4;}
void sub_002EAFC0_gen(void){pc_story_network_result_action(sub_00065470_gen,0u);}
void sub_002EB030_gen(void){pc_story_network_result_action(sub_00065470_gen,0u);}
void sub_002EC090_gen(void){pc_story_network_result_action(sub_00065470_gen,0u);}
void sub_002EC650_gen(void){pc_story_network_result_action(sub_00065470_gen,0u);}
void sub_00065C70(void){marker=63;g_esp+=4;}
void sub_002EB030(void){marker=45;}
void sub_002CBBA0(void){marker=64;g_esp+=4;}
void pc_story_network_rewards_page(void (*original)(void));
static void reward_page_original(void){marker=65;g_esp+=4;}
static uint32_t exit_factory_target;
static int story_lobby_member(void);
static void exit_factory_original(void){
    exit_factory_target=WORD_AT(g_esp+8);
    if(exit_factory_target==0x4e99d4) {CHECK(story_lobby_member());WORD_AT(0x76b1a4)=12;}
    g_esp+=4;
}

void sub_002CBAF0(void){pc_story_network_rewards_page(reward_page_original);}
void sub_002CB550(void){CHECK(0);}
void sub_00078980(void){++reward_refreshes;g_esp+=4;}
void sub_000668F0(void){CHECK(0);}
void sub_00069A60(void){CHECK(0);}
void sub_002CB210(void){CHECK(0);}
void sub_00356870(void){CHECK(0);}
void sub_002CBB60(void){marker=66;g_esp+=4;}
void sub_00352640(void){marker=17;}void sub_00352650(void){marker=18;}void sub_00356490(void){marker=19;}
void sub_000D50E0(void){marker=8;}
void sub_00075B70(void){marker=1;} void sub_00071B10(void){marker=2;}
void sub_00071BE0(void){marker=71;}
void sub_00071C50(void){marker=3;} void sub_00079D60_gen(void){marker=4;}
void sub_000771D0(void){marker=5;} void sub_000770E0(void){marker=6;}
void sub_00079B70(void){CHECK(0);}
void sub_000DAC30(void){marker=20;}void sub_000D7550(void){marker=21;}
void sub_000C6390(void){marker=0x122;}void sub_000C63F0(void){marker=0x123;}void sub_000CBCF0(void){marker=0x124;}void sub_000CB3E0(void){marker=0xcb3e;}
static unsigned shot_begins,shot_ends;
void sub_00125F50(void){marker=0x125;}void sub_0025A570(void){marker=0x126;}
static unsigned human_pose_updates;
void sub_0005FEB0(void){}
void sub_0013A2C0(void){}
void sub_000C1950(void){marker=54;}
void sub_000B3630(void){marker=53;}
void sub_000A9070(void){marker=22;}void sub_0015BCA0(void){marker=23;}
void sub_0015BCC0(void){marker=24;}void sub_002402B0(void){marker=25;}
void sub_00353A90(void){marker=26;}
void sub_001BA2B0(void){marker=28;}void sub_001BFCA0(void){marker=29;}
void sub_001BA130(void){marker=30;}
void sub_001BA220(void){marker=9931;}
void sub_001B7680(void){marker=9935;}
static unsigned throws_shown,throws_local;static uint32_t throw_mode;static float throw_speed;
static void throw_original(void){++throws_local;g_esp+=4;}
void sub_00255EF0(void){marker=9932;}void sub_001E4030(void){marker=9933;}void sub_000462B0(void){marker=9934;}
static unsigned tank_updates,tank_steps,tank_impacts,tank_music;static uint32_t tank_step_damage,tank_impact_part,tank_impact_target;
static void tank_update_original(void){++tank_updates;g_esp+=4;}
static void tank_impact_original(void)
{++tank_impacts;const float hit=99.f;float health;const uint32_t tank=WORD_AT(WORD_AT(g_esp+4)+0x158);
 memcpy(&health,&WORD_AT(tank+0x1cc),4);health-=hit;memcpy(&WORD_AT(tank+0x1cc),&health,4);g_esp+=4;}
static unsigned loadout_ammo,loadout_grants,loadout_selections;
static unsigned loadout_round_awards;
static unsigned npc_names,npc_ctor_calls,npc_refreshes,npc_removed,npc_sent_size,npc_send_calls,npc_weapons_removed;
static unsigned char npc_sent[512],npc_sent_base[256],npc_sent_pose[256];
static unsigned npc_base_size,npc_pose_size;
static PcCharacterPose npc_last_pose;
static unsigned npc_pose_calls,npc_corpse_copies;
static unsigned story_shot_replays;
void pc_network_bots_present_shot(uint32_t entity,const PcNetworkBotShot *shot)
{CHECK(entity==0x72000 && (shot->serial==1 || (shot->serial==2 && shot->weapon==61)));++story_shot_replays;}
static uint32_t npc_constructor_position[4];
static int32_t npc_constructor_variant;
static unsigned story_hit_requests;
void pc_network_bots_request_hit(uint32_t context){CHECK(context==0x79000);++story_hit_requests;}
void pc_character_pose_present(uint32_t entity,const PcCharacterPose *pose)
{CHECK(entity==0x72000 || entity==0x74400);npc_last_pose=*pose;++npc_pose_calls;}
static uint32_t npc_primary_room;
void pc_network_bots_entity_room(uint32_t entity,uint32_t room)
{CHECK(entity==0x72000);npc_primary_room=room;WORD_AT(entity+0x34)=room;}
static float npc_refresh_center,npc_refresh_radius;
void pc_network_bots_entity_refresh(uint32_t entity)
{
    if(entity==0x74400 || entity==0x74800 || entity==0x74c00) return;
    CHECK(entity==0x72000);++npc_refreshes;
    memcpy(&npc_refresh_center,&WORD_AT(entity+0x1a8),4);
    memcpy(&npc_refresh_radius,&WORD_AT(entity+0x1c0),4);
}
#include "pc_physical_state.h"
void pc_rigid_body_capture(PcRigidBodyState *s,uint32_t e){(void)e;memset(s,0,sizeof *s);}
void pc_rigid_body_remove(uint32_t e){(void)e;}
static uint32_t pc_rigid_body_record(uint32_t e){(void)e;return 0;}
void sub_00165A40(void){abort();}
int pc_rigid_body_present(uint32_t e,const PcRigidBodyState *s){(void)e;(void)s;return 1;}
void pc_character_ragdoll_capture(PcRagdollState *s,uint32_t e){(void)e;memset(s,0,sizeof *s);}
static unsigned npc_rag_applies;
void pc_character_ragdoll_present(uint32_t e,const PcRagdollState *s){(void)e;if(s->count)npc_rag_applies++;}
void sub_0034FF30(void){}
static uint32_t guest_call(void (*fn)(void),unsigned count,...)
{
    uint32_t args[13];va_list ap;va_start(ap,count);CHECK(count<=13);
    for(unsigned i=0;i<count;i++)args[i]=va_arg(ap,uint32_t);
    va_end(ap);
    if(fn==sub_000C6390) {CHECK(count==1 && !args[0] && !view_steps);view_steps=1;return 0;}
    if(fn==sub_00125F50) {CHECK(count==2 && args[0]==0x3a2c68 && !args[1] && view_steps==1);view_steps=2;return 0;}
    if(fn==sub_000C63F0) {CHECK(count==2 && args[0]==0x3a0000 && !args[1] && view_steps==2);view_steps=3;return 0;}
    if(fn==sub_000CB3E0) {
        /* CB110 closes the other context's view; only the owned view may be in scope. */
        CHECK(count==3 && args[0]==0x1b0000 && WORD_AT(0x790950)==1 && WORD_AT(0x7b0c48)==WORD_AT(0x7b0c7c));
        WORD_AT(0x1b0218)=0x1b;WORD_AT(0x1b021c)=(WORD_AT(0x1b021c)&~0x01b00000u)|args[2]|1u;
        WORD_AT(0x1b0fd0)=args[1];WORD_AT(0x1b0fd4)=0;++shot_begins;return 0;
    }
    if(fn==sub_000CBCF0 && args[0]==0x1b0000) {
        CHECK(count==3 && !args[1] && args[2]==0x74400);WORD_AT(0x1b0218)=0;++shot_ends;return 0;
    }
    if(fn==sub_000CBCF0) {CHECK(count==3 && args[0]==0x3a0000 && !args[1] && args[2]==0x3a1000 && view_steps==3);view_steps=4;return 0;}
    if(fn==sub_0025A570) {CHECK(count==2 && !args[0] && args[1]==0x3a0224 && view_steps==4);view_steps=5;return 0;}
    if(fn==sub_0015BCC0_gen) {CHECK(count==1 && args[0]==0x90000);++retired_bodies;return 0;}
    if(fn==sub_000D2CE0) {CHECK(count==2 && (args[1]==16 || args[1]==256 || args[1]==2));WORD_AT(args[0]+0x114)=args[1];return 0;}
    if(fn==sub_002EC650_gen) {CHECK(!count);uint32_t sp=g_esp;sub_002EC650_gen();g_esp=sp;return 0;}
    if(fn==sub_003535C0) {CHECK(!count);++lobby_return_resets;return 0;}
    if(fn==sub_003544B0) {CHECK(!count);++lobby_return_dispatches;WORD_AT(0x76b1a4)=WORD_AT(0x76b140)==1?11:12;return 0;}
    if(fn==sub_00065470_gen || fn==sub_00065420 || fn==sub_001CC360) {
        CHECK(!count);marker=fn==sub_00065470_gen?62:fn==sub_00065420?74:75;return 0;
    }
    if(fn==sub_00069A60) {CHECK(count==1 && args[0]==1);return 0;}
    if(fn==sub_002CB210) {CHECK(!count);return 0;}
    if(fn==sub_002CB550) {CHECK(!count);return reward_count;}
    if(fn==sub_00356870) {CHECK(count==1 && !args[0]);return 1;}
    if(fn==sub_000668F0) {CHECK(!count && (WORD_AT(0x7de45c)&0x8000) && WORD_AT(0x78ad48)==story_lobby_mission);++reward_records;return 0;}
    if(fn==sub_00080F20) {CHECK(count==1 && args[0]==957);return 777;}
    if(fn==sub_001128C0) {
        CHECK(count==9 && args[0]==777 && args[1]==1 && args[2]==0x7f1e1e32 && args[3]==4 &&
              args[4]==0x3f800000 && args[5]==1 && args[6]==3);
        CHECK(WORD_AT(args[7])==0x3f800000 && WORD_AT(args[8]+4)==0xbf800000);
        ++blood_decals;return 1;
    }
    if(fn==sub_001B67E0) {CHECK(count==2 && args[0]==0x50000 && (args[1]==2 || args[1]==3));return ammo_loaded;}
    if(fn==sub_000D2DE0) {
        CHECK(count==1);const uint32_t context=args[0],body=WORD_AT(context+0x14);
        memcpy((uint8_t *)memory+body+0x64,(uint8_t *)memory+context+0xa8,12);
        ++rally_moves;return 0;
    }
    if(fn==sub_000A6F90) {
        CHECK(count==5 && args[0]==1345 && args[2]==args[1]+12 && !args[3] && !args[4]);
        CHECK(WORD_AT(args[1])==0x3f800000u && WORD_AT(args[2])==0x40000000u);
        const uint32_t broken=0x210000+0x2e8;
        WORD_AT(broken+0x20)=1;WORD_AT(broken+0x94)=1345;WORD_AT(broken+0x28)=0;
        ++barricade_meshes;return broken;
    }
    if(fn==sub_000A9070 && args[0]>=0x210000) {CHECK(count==1);WORD_AT(args[0]+0x28)|=0x80000000u;++world_removed;return 0;}
    if(fn==sub_000CC170) {CHECK(count==3 && args[0]==0x180000 && args[1]==0x40a00000 && args[2]==0x74400);++feed_starts;return 0;}
    if(fn==sub_000C9C90) {CHECK(count==0);++feed_stops;return 0;}
    if(fn==sub_00164C40) {CHECK(count==4 && args[1]==0x1234 && args[2]==0x4000 && !args[3]);++dialogue_plays;return 0;}
    if(fn==sub_001CB260) {CHECK(count==1);++dialogue_lips;return 0;}
    if(fn==sub_000C6100) {CHECK(count==1);return args[0]==0x4352434d?0x180000:0;}
    if(fn==sub_000D4B00 || fn==sub_000D4BE0) {
        const uint32_t context=0x6000+0x1584;
        CHECK(WORD_AT(0x7b0c48)==context && WORD_AT(0x790950)==1 && WORD_AT(0x7b0c7c)==context && args[0]==context);
        if(fn==sub_000D4B00) {
            CHECK(count==6 && args[1]==0x180000 && !args[2] && args[3]==4 && args[4]==11 && !args[5]);
            ++cine_begins;WORD_AT(context+0x114)=256;
            WORD_AT(WORD_AT(context+8)+0x218)=17;WORD_AT(WORD_AT(context+8)+0x26c)=args[1];
        } else {CHECK(count==1 && !WORD_AT(context+0x1580));++cine_ends;WORD_AT(context+0x114)=2;}
        return 0;
    }
    if(fn==sub_000653B0) {CHECK(count==1);++restart_calls;return 0;}
    if(fn==sub_00227430) {
        CHECK(count==2 && args[1]==0);++objective_popups;
        WORD_AT(0x7a6198)=6;WORD_AT(0x7a6198+0x164)=args[0];WORD_AT(0x7a6198+0x144)=0;
        return 0;
    }
    if(fn==sub_000FFDA0) {
        CHECK(count==6 && args[0]==0 && args[1]==2 && args[5]==65535);
        CHECK(WORD_AT(args[2])==WORD_AT(0x170000) && WORD_AT(args[3])==WORD_AT(0x170010));
        ++effect_emitters;return 0x150000;
    }
    if(fn==sub_000FFE40) {CHECK(count==2 && args[0]==0x150000);WORD_AT(0x150098)=args[1];return 0;}
    if(fn==sub_000D1EC0) {
        CHECK(count==4 && args[0]==0x6000+0x1584 && args[2]==0x3f6aaaabu);
        float amplitude,decay;memcpy(&amplitude,&args[1],4);memcpy(&decay,&args[3],4);
        CHECK(fabsf(amplitude-.45833334f)<.00001f && fabsf(decay-.18333334f)<.00001f);
        ++bomb_shakes;return 0;
    }
    if(fn==sub_000EFBD0) {
        if(args[0]==1 || args[0]==18 || args[0]==40 || args[0]==47) {
            CHECK(count==8 && args[1]==UINT32_MAX && !args[4] && !args[5] && !args[6] && args[7]==1);
            if(args[0]==1) CHECK(!args[3]);
            else CHECK(args[3] && WORD_AT(args[3])==0x3f800000u);
            CHECK(story_barrel_scope());++effect_barrels;return 0;
        }
        CHECK(count==8 && args[0]==39 && args[1]==UINT32_MAX && !args[4] && !args[5] && !args[6] && args[7]==1);
        ++effect_blasts;return 0;
    }
    if(fn==sub_00101660) {CHECK(count==5 && args[1]==0x7e && !args[2] && args[4]==65535);++effect_trails;return 0x160000;}
    if(fn==sub_000FF420) {CHECK(count==2 && args[0]==0x160000 && args[1]==0x42200000);return 0;}
    if(fn==sub_000FF490) {CHECK(count==2 && args[0]==0x160000);++effect_moves;return 0;}
    if(fn==sub_000FF200) {CHECK(count==1 && args[0]==0x160000);++effect_deletes;return 0;}
    if(fn==sub_0006A850) {CHECK(count==1);return 0x140000;}
    if(fn==sub_0006B8B0 || fn==sub_00234320) {CHECK(!count);++world_saves;
        if(fn==sub_00234320) WORD_AT(0x141000)=0x5150;
        return 0;}
    if(fn==sub_00227C90) {CHECK(count==1);++world_saves;return 0;}
    if(fn==sub_0006BA10 || fn==sub_00237500) {CHECK(!count);++world_restores;
        if(fn==sub_00237500) CHECK(WORD_AT(0x141000)==0x5150);
        return 0;}
    if(fn==sub_00227D60) {CHECK(count==1);++world_restores;return 0;}
    if(fn==sub_000618C0) {CHECK(!count);return g_ecx;}
    if(fn==sub_00061E90) {CHECK(count==2 && !args[1]);
        if(WORD_AT(0x7de314)==args[0]) return 0;
        WORD_AT(0x7de310)=WORD_AT(0x7de314);WORD_AT(0x7de314)=args[0];++section_loads;return 1;}
    if(fn==sub_0023EF90) {CHECK(count==1);return 0;}
    if(fn==sub_0017CF30) {CHECK(count==3);++board_calls;CHECK(!WORD_AT(WORD_AT(args[0]+0x7c)+0x70+args[2]*0x34));
        WORD_AT(WORD_AT(args[0]+0x7c)+0x70+args[2]*0x34)=WORD_AT(args[1]+0x2c);WORD_AT(WORD_AT(args[1]+0x150)+0x114)=0x400;return 0;}
    if(fn==sub_0025C5C0) {CHECK(count==1);return args[0]+1u;}
    if(fn==sub_0009A510) {CHECK(count==1);return 321u;}
    if(fn==sub_0025C440) {CHECK(count==5 && args[1]==321u && args[2]==2 && args[3]==1 && args[4]==1);
        ++section_moves;section_moved_slot=args[0];return 0;}
    if(fn==sub_0025EF80) {
        CHECK(count==1);const uint32_t before=g_esp;g_esp-=16;
        WORD_AT(g_esp)=0x1234;WORD_AT(g_esp+4)=args[0];sub_0025EF80();g_esp=before;return 0;
    }
    if(fn==sub_0025EAD0) {
        CHECK(count==1 && g_edx==(1u<<g_ecx));
        const unsigned slot=(g_ebx-WORD_AT(0x75f5d0))/0x238;
        CHECK(slot>=2 && slot<4 && args[0]==WORD_AT(0x7b0c48)+slot*0x1584);
        WORD_AT(g_ebx)=g_ecx;WORD_AT(g_ebx+4)|=g_edx;++checkpoint_extras;return 0;
    }
    if(fn==sub_0025EC70) {
        CHECK(count==0);const unsigned slot=(g_ebx-WORD_AT(0x75f5d0))/0x238;
        CHECK(slot<4 && g_eax==WORD_AT(0x7b0c48)+slot*0x1584);
        if(checkpoint_final_restore) {
            WORD_AT(WORD_AT(WORD_AT(g_eax+0x14)+0x7c)+0x54c+25)=1;
            ++checkpoint_inventory_restores;
        } else {CHECK(slot>=2);++checkpoint_extra_restores;}
        return 0;
    }
    if(fn==sub_001BA2B0) {
        CHECK(count==3 && ((args[1]==25 && args[2]==8) || (args[1]==32 && args[2]==6)));loadout_ammo+=args[2];return 8;
    }
    if(fn==sub_001B7680) {CHECK(count==13 && !args[2] && args[10]==2);++throws_shown;throw_mode=WORD_AT(args[1]+0x30);memcpy(&throw_speed,&WORD_AT(args[9]+8),4);return 0;}
    if(fn==sub_00255EF0) {CHECK(count==3 && !args[1]);++tank_steps;tank_step_damage=args[2];WORD_AT(0x78b594)=args[2]?10:9;return 0;}
    if(fn==sub_001E4030) {CHECK(count==1);++tank_impacts;tank_impact_target=WORD_AT(args[0]+0x158);tank_impact_part=WORD_AT(args[0]+0x15c);return 0;}
    if(fn==sub_000462B0) {CHECK(count==1 && args[0]==3);++tank_music;return 0;}
    if(fn==sub_001BA220) {
        CHECK(count==3 && ((args[1]==2 && args[2]==60) || (args[1]==3 && args[2]==5)));
        int16_t before;memcpy(&before,(uint8_t *)memory+args[0]+0x61e+args[1]*2,2);
        const int16_t after=(int16_t)(before+args[2]);memcpy((uint8_t *)memory+args[0]+0x61e+args[1]*2,&after,2);
        ++loadout_round_awards;return args[2];
    }
    if(fn==sub_001BFCA0) {
        CHECK(count==2 && (args[1]==25 || args[1]==32 || args[1]==5 || args[1]==56));((uint8_t *)memory)[args[0]+0x54c+args[1]]=1;
        ++loadout_grants;return 0;
    }
    if(fn==sub_001BA130) {CHECK(count==2 && (args[1]==25 || args[1]==32 || args[1]==5 || args[1]==56 || args[1]==1));WORD_AT(args[0]+0x94)=args[1];++loadout_selections;return 0;}
    if(fn==sub_00353A90) {
        CHECK(count==5 && args[0]==0x30000 && args[1]==0x1e && args[3]<=256u);
        CHECK(args[4]==1 || WORD_AT(args[2]+4)==0x37504e53u || WORD_AT(args[2]+4)==0x37505053u || WORD_AT(args[2]+4)==0x38594353u);
        ++npc_send_calls;npc_sent_size=args[3];memcpy(npc_sent,(uint8_t *)memory+args[2],args[3]);
        if(WORD_AT(args[2]+4)==0x37504e53u){npc_base_size=args[3];memcpy(npc_sent_base,npc_sent,args[3]);}
        if(WORD_AT(args[2]+4)==0x37505053u){npc_pose_size=args[3];memcpy(npc_sent_pose,npc_sent,args[3]);}
        return 0;
    }
    if(fn==sub_000B3630) {
        CHECK(count==1 && args[0]==0x72000 && npc_weapons_removed==2);
        const uint32_t actor=WORD_AT(0x7207c);
        CHECK(!WORD_AT(actor+0x74) && !WORD_AT(actor+0x10) && !WORD_AT(actor+0x14));
        CHECK(guest_writable(WORD_AT(actor+0xbf0),0x60));
        WORD_AT(0x75020)=0x1000;++npc_corpse_copies;return 0x75000;
    }
    if(fn==sub_000DAC30) {
        CHECK(count==10 && args[0]==12 && args[1]==12 && args[2]==2);
        memcpy(npc_constructor_position,args+3,sizeof npc_constructor_position);
        npc_constructor_variant=(int32_t)args[9];
        const uint32_t actor=WORD_AT(0x7356d8)+args[2]*0xea0;
        WORD_AT(actor)=0x72000;WORD_AT(actor+8)=args[2];WORD_AT(0x7207c)=actor;
        WORD_AT(actor+0x48)=12u|(12u<<16);++npc_ctor_calls;return 0x72000;
    }
    if(fn==sub_000D7550){CHECK(count==2);WORD_AT(args[0]+0x84)=args[1];return 0;}
    if(fn==sub_0005FEB0){
        CHECK(count==1 && !WORD_AT(args[0]+0x15c));++human_pose_updates;
        const uint32_t model=WORD_AT(args[0]+4);float time;
        memcpy(&time,(uint8_t *)memory+model+0xdc,4);time+=1.f/60.f;
        memcpy((uint8_t *)memory+model+0xdc,&time,4);return 0;
    }
    if(fn==sub_002402B0){CHECK(count==2);npc_names++;WORD_AT(args[1]+0x60)=args[0];return 0;}
    if(fn==sub_0015BCA0) {
        CHECK(count==1);const unsigned n=WORD_AT(0x74c37c);
        WORD_AT(0x7a3580+n*4)=WORD_AT(args[0]+0x7c);WORD_AT(0x74c37c)=n+1;return 0;
    }
    if(fn==sub_0015BCC0) {
        CHECK(count==1);const uint32_t actor=WORD_AT(args[0]+0x7c);
        const unsigned n=WORD_AT(0x74c37c);
        for(unsigned i=0;i<n;i++) if(WORD_AT(0x7a3580+i*4)==actor) {
            for(unsigned j=i+1;j<n;j++)WORD_AT(0x7a3580+(j-1)*4)=WORD_AT(0x7a3580+j*4);
            WORD_AT(0x74c37c)=n-1;break;
        }
        return 0;
    }
    if(fn==sub_000A9070){CHECK(count==1);
        if(args[0]==0x73000 || args[0]==0x73400) {++npc_weapons_removed;WORD_AT(args[0]+0x28)|=0x80000000u;}
        else ++npc_removed;
        return 0;}
    if(fn==sub_000D7780){CHECK(count==2 && args[0]==args[1] &&
        args[0]==((uint8_t *)memory)[0x7de414+player_asset_calls]);++player_asset_calls;return 0;}
    if(fn==sub_000622D0){CHECK(count==3 && args[0]==0x478784 && !args[1] && args[2]==1);return 1;}
    if(fn==sub_0025EE60){CHECK(count==1 && args[0]==0);return story_checkpoint;}
    if(fn==sub_0009A420_gen){CHECK(count==1 && args[0]==77);return 0x78000;}
    if(fn==sub_000CF060_gen){CHECK(count==1 && WORD_AT(args[0])==1 && !WORD_AT(0x6b988c));++pad_fallbacks;return 77;}
    else if(fn==sub_0003D7B0 && count==1 && args[0]==0x17a8){return 0x33000;}
    else if(fn==sub_0003D7B0 && count==1 && args[0]==0x17a7){return 0x33020;}
    else if(fn==sub_0003D7B0){
        if(count==1 && args[0]>=0x3d5 && args[0]<=0x3d7) return 0x8100+48+(args[0]-0x3d5)*32;
        CHECK(count==1 && (args[0]==22 || args[0]==33));return args[0]==33?0xd000:0xb000;
    }
    else if(fn==sub_00040F00){CHECK(count==2 && args[0]==0xb000);return 0xc000;}
    else if(fn==sub_0003F8D0){CHECK(count==0);}
    else if(fn==sub_0003FCF0){CHECK(count==4);float height=10.f,width=100.f;memcpy(&WORD_AT(args[1]),&height,4);memcpy(&WORD_AT(args[0]),&width,4);}
    else if(fn==sub_0003FA10){CHECK(count==1);return 3;}
    else if(fn==sub_00154FE0){CHECK(count==2);return args[0];}
    else if(fn==sub_00041DC0){
        CHECK(count==4);
        if(args[2]==0xc000) ++briefing_draws;
        else {
            CHECK(!strcmp((char *)(g_xbox_mem_offset+args[2]),"2401  Hard  2/4 Players"));
            float scale;memcpy(&scale,&WORD_AT(0x7e7270),4);CHECK(scale>.64f && scale<.66f);
            ++status_draws;
        }
    }
    else if(fn==sub_00079B70){CHECK(count==2);next_parent=args[0];next_menu=args[1];}
    else if(fn==sub_00065940){
        if(factory_reward_go) {
            CHECK(count==1 && args[0]==0x78ad58 && WORD_AT(0x78ad48)==0 && WORD_AT(0x78ad50)==3 && WORD_AT(0x78ad54)==1);
            memset((uint8_t *)memory+0x78ad58,0,0xa0);
            ((uint8_t *)memory)[0x78ad58]=1;((uint8_t *)memory)[0x78ad59]=1;
            ((uint8_t *)memory)[0x78adac]=3;((uint8_t *)memory)[0x78adad]=10;((uint8_t *)memory)[0x78adae]=2;
            WORD_AT(0x78adb0)=0x80008;WORD_AT(0x78ad48)=1;WORD_AT(0x78ad50)=1;
            ++story_factories;return 0;
        }
        CHECK(count==1 && args[0]==0x78ad58 && WORD_AT(0x78ad2c)==4 && WORD_AT(0x78ad48)==1 &&
            (WORD_AT(0x78ad54)&255)==2 && WORD_AT(0x78ad50)==0);
        /* Cover original no-intro fallthrough as well as an intro config. */
        memset((uint8_t *)memory+0x78ad58,0,0xa0);
        ((uint8_t *)memory)[0x78ad58]=1;((uint8_t *)memory)[0x78ad59]=1;
        ((uint8_t *)memory)[0x78adad]=10;((uint8_t *)memory)[0x78adae]=2;
        ((uint8_t *)memory)[0x78adac]=factory_intro?24:3;
        ((uint8_t *)memory)[0x78ad58+0x9b]=7;
        WORD_AT(0x78adb0)=factory_intro?0x20000000:0x80008;
        WORD_AT(0x78ad50)=factory_intro?0:1;
        ((uint8_t *)memory)[0x78ad58+0x60]=0x5a;
        ++story_factories;
    }
    else if(fn==sub_00352640){CHECK(count==0);return 255;}
    else if(fn==sub_00352650){CHECK(count==1);story_generation=args[0];}
    else if(fn==sub_00356490){CHECK(count==1 && args[0]==0x9000);++story_broadcasts;WORD_AT(0x76b1a4)=10;}
    else if(fn==sub_00359EB0){CHECK(count==2 && args[0]==0 && args[1]==1);++ready_calls;((uint8_t *)memory)[WORD_AT(0x774028)+0x2fa]=1;}
    else if(fn==sub_000D50E0 && count==2 && !args[1]){
        CHECK(args[0]==0x6000 && WORD_AT(args[0]+4)==UINT32_MAX && WORD_AT(0x76b180)==1);
        CHECK(!context_spawns_owner);WORD_AT(args[0]+0x114)=2;++replica_spawns;
    }
    else if(fn==sub_000D50E0){
        if(args[0]==0x7584)context_spawns_owner=1;
        CHECK(count==2 && args[1]==1 && (args[0]==0x6000 || args[0]==0x7584));
        CHECK((WORD_AT(args[0]+0x114)==16 || WORD_AT(args[0]+0x114)==4 ||
            (WORD_AT(args[0]+0x114)==2 && WORD_AT(args[0]+4)!=UINT32_MAX)) && WORD_AT(args[0]+0x1504)==0x7fffffff);
        WORD_AT(args[0]+0x114)=2;++context_spawns;
    }
    else if(fn==sub_00075B70){
        if(reward_wait_build){CHECK(count==5 && !args[3] && !args[4]);CHECK(!strcmp((char *)(g_xbox_mem_offset+args[1]),"Mission complete"));++reward_wait_panels;return 0;}
        CHECK(count==5 && args[4]==0x1237e);difficulty_rows=0;}
    else if(fn==sub_00079D60_gen){
        if(reward_wait_build){CHECK(count==6 && args[2]==1 && !args[4] && !args[5]);CHECK(!strcmp((char *)(g_xbox_mem_offset+args[0]),"Waiting for host to start the next mission."));++reward_wait_rows;return 0;}
        if(count==6 && args[4]==0x2ebc30){++restart_rows;return 0;}
        if(count==6 && args[4]==0x2ebd50){CHECK(args[2]<=1u);return 0;}
        static const char *names[]={"Easy","Normal","Hard"};
        CHECK(count==6 && difficulty_rows<3 && args[1]==difficulty_rows && args[4]==0x1237d && args[5]==0x12020);
        CHECK(!strcmp((char *)(g_xbox_mem_offset+args[0]),names[difficulty_rows]));++difficulty_rows;
    }else if(fn==sub_000771D0){CHECK(count==1);++finalized;}
    else if(fn==sub_000770E0){CHECK(count==2);highlighted=args[1];}
    else if(fn==sub_00071BE0) CHECK(count==3 && args[0]==1 && args[1]==0x41100000u && args[2]==0);
    else CHECK(fn==sub_00071B10 || fn==sub_00071C50);
    return 0;
}
static int disconnect_in_tick;
void sub_001A8D30(void)
{
    CHECK(!(WORD_AT(0x6b94d8)&0x50));
    ++ticks;WORD_AT(0x6b94d8)|=0x800;
    if(disconnect_in_tick) WORD_AT(0x76b1a4)=0;
    g_esp+=4;
}
void sub_001A8F30(void)
{CHECK(!(WORD_AT(0x6b94d8)&0x50));CHECK(!WORD_AT(0x21bc));WORD_AT(0x212c)=0x9999;++ticks;g_esp+=4;}
void sub_002CB090(void){CHECK(WORD_AT(0x78ad2c)==4);selectors|=1;g_esp+=4;}
void sub_002D62F0(void){CHECK(0);}
void sub_002CAFE0(void)
{
    CHECK(0); /* Story settings must not enter the original local load path. */
}
#endif
#define STORY_SELECT_CB 0x1237du
#define STORY_BUILD_CB 0x1237cu
#define STORY_BACK_CB 0x1237eu
#ifdef _WIN32
static int load_probe_enabled;
static const char *load_getenv(const char *name)
{return load_probe_enabled && (!strcmp(name,"TSFP_STORY_LOAD_PROBE") ||
    !strcmp(name,"TSFP_STORY_TRACE"))?"1":NULL;}
#endif
#ifdef _WIN32
int pc_network_bots_preserve_corpse(uint32_t body,uint32_t spawn){(void)body;(void)spawn;return 0;}
void pc_network_bots_remove_body(void (*original)(void)){original();}
#endif
#if defined(_WIN32) || defined(TSFP_NATIVE_NETWORK)
static inline int multiplayer_profile_save(void (*original)(void)){(void)original;return 0;}
#endif
#include "pc_story_lobby.inc"
#ifdef _WIN32
#define getenv load_getenv
#endif
#ifdef _WIN32
static int story_online_return_menu(void (*original)(void)){(void)original;return 0;}
#endif
#ifdef _WIN32
void pc_character_ragdoll_preserve(uint32_t e,uint32_t c){(void)e;(void)c;}
#include "pc_character_corpses.inc"
#endif
#include "pc_story_load.inc"
#ifdef _WIN32
BOOL xbox_translate_path(const char *path,WCHAR *out,DWORD bytes)
{(void)path;(void)out;(void)bytes;return 0;}
void sub_0003DFA0(void){marker=201;}
#endif
#ifdef _WIN32
static unsigned reward_rows;
static void reward_row_original(void)
{CHECK(WORD_AT(g_esp+12)==0x21 && WORD_AT(g_esp+20)==0x2eb0a0);++reward_rows;g_esp+=4;}
static void frame_original(void);
static StoryNpcSpawn npc_captured_spawn(void)
{
    StoryNpcSpawn s;memset(&s,0,sizeof s);memcpy(&s,npc_sent_base+4,STORY_NPC_BASE_BYTES);
    if(s.pose_present){StoryNpcPoseMessage p;memcpy(&p,npc_sent_pose+4,sizeof p);s.pose=p.pose;}
    return s;
}
static void npc_deliver(const StoryNpcSpawn *s,unsigned parts)
{
    const uint32_t checksum=story_npc_checksum(s);
    StoryNpcBaseMessage base;memcpy(base.state,s,STORY_NPC_BASE_BYTES);base.checksum=checksum;
    const StoryNpcPoseMessage pose={STORY_NPC_POSE_MAGIC,s->match,s->slot,s->serial,checksum,s->pose};
    /* Deliberately deliver pose before physical state to exercise assembly. */
    for(unsigned pass=0;pass<2;pass++) {
        const unsigned part=pass?1u:2u;
        if(!(parts&part) || (part==2u && !s->pose_present))continue;
        const void *packet=part==1u?(const void *)&base:(const void *)&pose;
        const unsigned size=part==1u?sizeof base:sizeof pose;
        memcpy((uint8_t *)memory+0x90000,packet,size);
        g_esp=0x1800;WORD_AT(g_esp+4)=0x31000;WORD_AT(g_esp+8)=0x90000;
        WORD_AT(g_esp+12)=0x1e;WORD_AT(g_esp+16)=size+4;
        pc_story_network_npc_receive(frame_original);
    }
}
#endif

#ifdef _WIN32
static void npc_constructor_original(void)
{
    const uint32_t slot=WORD_AT(g_esp+12),actor=WORD_AT(0x7356d8)+slot*0xea0;
    WORD_AT(actor)=0x70000;WORD_AT(actor+8)=slot;WORD_AT(0x7007c)=actor;
    WORD_AT(actor+0x48)=WORD_AT(g_esp+4)|(WORD_AT(g_esp+8)<<16);
    g_eax=0x70000;g_esp+=4;
}
static void npc_spawn_original(void)
{
    const uint32_t actor=WORD_AT(WORD_AT(g_esp+4)+0x7c);
    WORD_AT(actor+0x10)=2;WORD_AT(actor+0x24)=1;WORD_AT(actor+0x84)=5;WORD_AT(actor+0x94)=14;
    WORD_AT(0x70028)=0x71;WORD_AT(0x70230)=59;WORD_AT(0x70258)=7;
    WORD_AT(0x70004)=0x74000;WORD_AT(0x740d4)=42;WORD_AT(0x7412c)=43;
    const float channel=.25f,radius=.5f;memcpy(&WORD_AT(0x740dc),&channel,4);
    memcpy(&WORD_AT(0x701a8),&channel,4);memcpy(&WORD_AT(0x701c0),&radius,4);
    const float health=20.f,pos=3.f;
    memcpy(&WORD_AT(0x701cc),&health,4);memcpy(&WORD_AT(0x701d8),&health,4);
    memcpy(&WORD_AT(0x70064),&pos,4);
    WORD_AT(0x74c37c)=3;WORD_AT(0x7a3588)=actor;g_eax=0x55;g_esp+=4;
}
#endif
#ifdef _WIN32
#undef getenv
#endif
#ifdef _WIN32
static unsigned failure_original_calls;
static uint32_t pad_original_result=UINT32_MAX;
static int pad_local_contract;
static void pad_original(void){
    if(pad_local_contract) {
        const uint32_t context=WORD_AT(g_esp+4);
        CHECK(WORD_AT(context)<=1 && !WORD_AT(0x6b988c) && WORD_AT(context+0x1504)==0x7fffffff);
        g_eax=(story_checkpoint?9000u:8000u)+WORD_AT(context);
    } else g_eax=pad_original_result;
    g_esp+=4;
}
static void team_original(void)
{WORD_AT(WORD_AT(g_esp+4)+0x84)=WORD_AT(g_esp+8);g_eax=77;g_esp+=4;}
static void team_init_original(void)
{const uint32_t actor=WORD_AT(g_esp+4);WORD_AT(actor+0x84)=WORD_AT(actor+8)+1;g_eax=91;g_esp+=4;}
static unsigned hit_original_calls;
static void hit_trace_original(void)
{
    const uint32_t entity=WORD_AT(WORD_AT(g_esp+4));float health;
    memcpy(&health,(uint8_t *)memory+entity+0x1cc,4);health-=2.5f;
    memcpy((uint8_t *)memory+entity+0x1cc,&health,4);
    ++hit_original_calls;g_eax=23;g_esp+=4;
}
static void loadout_ammo_original(void){g_eax=9;g_esp+=4;}
static void loadout_grant_original(void)
{((uint8_t *)memory)[WORD_AT(g_esp+4)+0x54c+WORD_AT(g_esp+8)]=1;g_eax=11;g_esp+=4;}
static void start_tag_original(void){CHECK(WORD_AT(g_esp+4)==77);g_eax=1001;g_esp+=4;}
static unsigned script_original_calls;
static void script_original(void)
{++script_original_calls;WORD_AT(0x7de45c)|=0x2000000;WORD_AT(0x6114)=256;g_eax=19;g_esp+=4;}
static void reset_original(void)
{++script_original_calls;WORD_AT(0x6114)=2;g_eax=33;g_esp+=4;}
static void frame_original(void){++failure_original_calls;g_esp+=4;}
static void stage_original(void)
{
    CHECK(WORD_AT(0x78ad50)==2 && WORD_AT(0x78ad48)==0 && WORD_AT(0x7de458)==0x80008);
    CHECK(WORD_AT(0x7de45c)&0x8000);CHECK(WORD_AT(0x79094c)==2 || WORD_AT(0x79094c)==106);
    g_eax=77;g_esp+=4;
}
static uint32_t meter_actor,meter_draw_tag;
static void meter_draw_original(void)
{const uint32_t d=WORD_AT(meter_actor+0xbf0);meter_draw_tag=d?WORD_AT(d+0x28):0;g_esp+=4;}
static uint32_t leave_stage_flags;
static void leave_stage_original(void){leave_stage_flags=WORD_AT(0x7de458);g_esp+=4;}
static void visibility_original(void)
{WORD_AT(0x74010)=0x1234ffffu;WORD_AT(0x74410)=0x5678ffffu;WORD_AT(0x1c0010)=0x170000u;
 WORD_AT(0x7b4cc0)=0x74000;WORD_AT(0x7b54d8)=4;
 WORD_AT(0x74000)=0x74400;WORD_AT(0x74400)=0x1d0000;WORD_AT(0x1d0000)=0x1e0000;WORD_AT(0x1e0000)=0;
 WORD_AT(0x1d0010)=0x1234ffffu;WORD_AT(0x1d000c)=0xffffu;g_esp+=4;}
static void result_menu_original(void)
{CHECK(WORD_AT(0x7ba9e0)==0 && WORD_AT(0x7b0c7c)==WORD_AT(0x7b0c48));g_eax=77;g_esp+=4;}
static void world_remove_original(void)
{WORD_AT(WORD_AT(g_esp+4)+0x28)|=0x80000000u;g_eax=37;g_esp+=4;}
static void blood_original(void){g_eax=1;g_esp+=4;}
static unsigned network_starts;
static void ready_original(void){
    CHECK(WORD_AT(0x790950)==0 && !(WORD_AT(0x7de458)&0x20000000));
    WORD_AT(0x76b1a4)=15;g_eax=17;g_esp+=4;++network_starts;
}
static uint32_t authored_flags;
static void asset_original(void){authored_flags=WORD_AT(g_esp+4u);g_eax=23;g_esp+=4u;}
static unsigned removed_characters;
static void remove_character_original(void){++removed_characters;--WORD_AT(0x74c37c);g_esp+=4;}
static void failure_original(void)
{++failure_original_calls;WORD_AT(0x7de30c)=8;WORD_AT(0x7de45c)=0x10000;g_esp+=4;}
#endif
#ifdef _WIN32
static void row_original(void)
{CHECK(WORD_AT(g_esp+20)==STORY_SELECT_CB);g_esp+=4;}
static void header_original(void)
{CHECK(WORD_AT(g_esp+24)==STORY_BUILD_CB);g_esp+=4;}
static void rewrite_row(uint32_t caller,uint32_t target)
{
    g_esp=0x1000;WORD_AT(g_esp)=caller;WORD_AT(g_esp+20)=target;
    CHECK(pc_story_lobby_button(row_original));
    CHECK(g_esp==0x1004 && WORD_AT(0x1014)==target);
}
static void call(uint32_t address)
{
    g_esp=0x1000;WORD_AT(0x1004)=0x2000;
    void (*fn)(void)=story_lobby_lookup(address);CHECK(fn);
    fn();CHECK(g_esp==0x1004);
}
static int story_barrel_scope(void){return story_effect_barrel_replay!=0;}
static unsigned effect_decisions;
static void effect_factory_original(void){g_eax=0x150000;WORD_AT(0x150098)=0;g_esp+=4;}
static void effect_decision_original(void)
{
    const uint32_t outer=g_esp;++effect_decisions;g_esp=0x2000;
    WORD_AT(g_esp+4)=0;WORD_AT(g_esp+8)=2;WORD_AT(g_esp+12)=0x170000;
    WORD_AT(g_esp+16)=0x170010;WORD_AT(g_esp+20)=0;WORD_AT(g_esp+24)=65535;
    pc_story_network_effect_create(effect_factory_original,0);
    WORD_AT(0x150098)=0x7f123456;g_esp=outer+4;g_eax=99;
}
#endif
#include "story_campaign_lifecycle.inc"
int main(void)
{
#ifndef _WIN32
    CHECK(pc_story_network_player_limit()==0u);
    pc_story_network_lobby_config(); /* Must link and remain safe without guest RAM. */
#endif
#ifdef _WIN32
    (void)pc_network_bot_state_valid; /* This fixture exercises Story state instead. */
    (void)story_rewards_profiles_capture; /* The menu owns this included entry point. */
    g_xbox_mem_offset=(uintptr_t)memory;
    WORD_AT(0x4d1ac6)=2; /* Authored mission-one gameplay scene for transition adapters. */
    WORD_AT(0x76b140)=1;WORD_AT(0x76b1a4)=11;
    WORD_AT(0x2004)=0x4e99c4;WORD_AT(0x202c)=0x3000;
    WORD_AT(0x2148)=1;WORD_AT(0x2158)=2;
    WORD_AT(0x78ad2c)=13;WORD_AT(0x78ae08)=7;
    WORD_AT(0x78ad48)=0xaabbccdd;
    g_esp=0x1000;WORD_AT(g_esp)=0x1a8dfc;WORD_AT(g_esp+8)=0x145;
    WORD_AT(g_esp+24)=0x197890;
    CHECK(pc_story_lobby_button(header_original) && g_esp==0x1004 && WORD_AT(0x1018)==0x197890);
    WORD_AT(0x1008)=0x4000;WORD_AT(0x4014)=0x145;story_lobby_mission=4;
    call(STORY_BUILD_CB);CHECK(header_mission==4 && WORD_AT(0x4014)==0x145);
    WORD_AT(0x4014)=9;call(STORY_BUILD_CB);CHECK(header_fallback==1);
    story_lobby_mission=0;
    online_mode=PC_ONLINE_ARCADE;CHECK(!story_lobby_lookup(0x1a8d30));
    online_mode=PC_ONLINE_STORY;
    WORD_AT(0x76b140)=2;CHECK(!story_lobby_lookup(0x1a8d30));WORD_AT(0x76b140)=1;
    CHECK(!story_lobby_lookup(0x2cb090));
    allocation_ok=0;call(0x1a8d30);CHECK(!story_lobby_captions);
    allocation_ok=1;WORD_AT(0x6b94d8)=0x41;call(0x1a8d30);
    CHECK(next_parent==0x3000 && next_menu==0x5238e0 && story_lobby_options==1);
    CHECK(WORD_AT(0x6b94d8)==0x841 && ticks==2);
    CHECK(WORD_AT(0x2148)==1 && WORD_AT(0x2158)==2);
    CHECK(!strcmp((char *)(g_xbox_mem_offset+WORD_AT(0x214c)),"Back"));
    CHECK(!strcmp((char *)(g_xbox_mem_offset+WORD_AT(0x215c)),"Player Progress"));
    call(0x2cb090);CHECK(WORD_AT(0x78ad2c)==13 && selectors==1);
    rewrite_row(0x2cb149,0x2cafe0);
    g_esp=0x1000;WORD_AT(g_esp)=0x2cb14a;
    CHECK(!pc_story_lobby_button(row_original) && g_esp==0x1000);
    WORD_AT(0x2004)=0x5238e0;
    WORD_AT(0x218c)=13;call(0x2cafe0);CHECK(story_lobby_options==1);
    WORD_AT(0x218c)=12;call(STORY_SELECT_CB);
    CHECK(story_lobby_mission==12 && WORD_AT(0x78ad48)==0xaabbccdd && WORD_AT(0x78ad2c)==13 && WORD_AT(0x78ae08)==7);
    CHECK(story_lobby_options==2 && next_menu==story_difficulty_descriptor && next_parent==0x3000);
    CHECK(WORD_AT(story_difficulty_descriptor)==STORY_BUILD_CB);
    WORD_AT(0x2004)=story_difficulty_descriptor;
    CHECK(!story_lobby_lookup(0x2cad80)); /* The trophy drawer is not a Select action. */
    call(STORY_BUILD_CB);CHECK(WORD_AT(0x78ad2c)==13 && selectors==1);
    CHECK(difficulty_rows==3 && finalized==1 && highlighted==0);
    WORD_AT(0x5236c4)=1;const uint32_t original_mission=WORD_AT(0x78ad48);
    call(STORY_BODY_CB);CHECK(difficulty_draws==1 && story_lobby_options==2 && WORD_AT(0x5236c4)==1 && WORD_AT(0x78ad48)==original_mission);
    call(STORY_BACK_CB);CHECK(story_lobby_options==1 && next_menu==0x5238e0);
    CHECK(story_lobby_mission==12 && WORD_AT(0x78ad48)==0xaabbccdd);
    WORD_AT(0x2004)=0x5238e0;call(STORY_SELECT_CB);
    CHECK(story_lobby_options==2 && next_menu==story_difficulty_descriptor);
    WORD_AT(0x2004)=story_difficulty_descriptor;
    WORD_AT(0x78ad54)=0x12345600;
    WORD_AT(0x218c)=3;call(STORY_SELECT_CB);CHECK(story_lobby_options==2);
    WORD_AT(0x218c)=2;call(STORY_SELECT_CB);
    CHECK(story_lobby_difficulty==2 && WORD_AT(0x78ad54)==0x12345600 && !story_lobby_options);
    CHECK(next_menu==0x4e99c4 && !story_lobby_lookup(0x2cad80));
    WORD_AT(0x2004)=0x4e99c4;
    WORD_AT(0x6b94d8)=0x10;call(0x1a8d30);CHECK(next_menu==0x523940);
    next_menu=0;disconnect_in_tick=1;WORD_AT(0x6b94d8)=0x40;
    call(0x1a8d30);CHECK(!next_menu && WORD_AT(0x6b94d8)==0x840);
    CHECK(!story_lobby_lookup(0x1a8d30));
    /* Disabled/Arcade/malformed configs must remain untouched. Host config
       crosses the same interface as a received guest start config. */
    {
        uint8_t *config=(uint8_t *)memory+0x78ad58;
        uint8_t before[0xa0];
        WORD_AT(0x76b140)=1;WORD_AT(0x76b108)=1;WORD_AT(0x76b1a4)=11;
        story_lobby_mission=1;story_lobby_difficulty=2;
        WORD_AT(0x4d1ac6+0x44)=3;
        memset(config,0,0xa0);config[0]=2;config[1]=1;
        memcpy(before,config,sizeof before);
        online_mode=PC_ONLINE_NONE;
        CHECK(!pc_story_network_prepare(0x78ad58) && !memcmp(config,before,sizeof before));
        load_probe_enabled=1;online_mode=PC_ONLINE_ARCADE;
        CHECK(!pc_story_network_prepare(0x78ad58) && !memcmp(config,before,sizeof before));
        online_mode=PC_ONLINE_STORY;
        WORD_AT(0x77728c)=1;WORD_AT(0x77728c+0x124)=1;
        WORD_AT(0x77728c+4*0x124)=1;
        CHECK(!pc_story_network_prepare(0x78ad58)); /* occupied ID4 exceeds bound */
        WORD_AT(0x77728c+4*0x124)=0;
        config[0]=16; /* actual paired start-builder capacity, not two humans */
        config[4]=0xa9;
        load_probe_enabled=0; /* typed Story works without a test-only gate */
        CHECK(!pc_story_network_prepare(0x7fffff));
        CHECK(pc_story_network_prepare(0x78ad58));
        CHECK(pc_story_network_player_limit()==4);
        pc_story_network_lobby_config();
        CHECK(config[0x54]==3 && config[0x55]==10 && config[0x56]==2 && config[0x57]==2);
        CHECK(config[0]==2 && config[1]==1 && config[4]==0xa9);
        CHECK(config[0]==2 && config[1]==1 && !config[2] && config[0x54]==3 && config[0x57]==2);
        CHECK(story_factories==1 && config[0x60]==0x5a && config[4]==0xa9 && WORD_AT(0x78ad2c)==13);
        WORD_AT(0x76b1a4)=10;CHECK(pc_story_network_prepare(0x78ad58));
        CHECK(story_factories==1); /* pending copy must not rebuild/reseed the serialized config */
        CHECK(config[0x14]==12 && config[0x15]==0 && WORD_AT(0x78adb0)==0x80008);
        memcpy((uint8_t *)memory+0x9000,config,0xa0);
        WORD_AT(0x76b140)=2;story_lobby_mission=0;story_lobby_difficulty=0;
        CHECK(pc_story_network_prepare(0x9000));
        CHECK(story_lobby_mission==1 && story_lobby_difficulty==2);
        ((uint8_t *)memory)[0x9055]=0;
        CHECK(!pc_story_network_prepare(0x9000)); /* Arcade rule cannot be Story */
        ((uint8_t *)memory)[0x9055]=10;
        ((uint8_t *)memory)[0x9000]=16;
        CHECK(!pc_story_network_prepare(0x9000)); /* guests never invent a roster */
        ((uint8_t *)memory)[0x9000]=2;
        WORD_AT(0x78ad20)=13;WORD_AT(0x78ad2c)=13;WORD_AT(0x76b1a4)=10;
        pc_story_network_activate();
        CHECK(WORD_AT(0x78ad20)==4 && WORD_AT(0x78ad2c)==13 && WORD_AT(0x76b1a4)==10);
        CHECK(WORD_AT(0x78ad48)==1 && WORD_AT(0x78ad50)==1 && (WORD_AT(0x78ad54)&255)==2);
        WORD_AT(0x7de30c)=7;WORD_AT(0x7de45c)=0;g_esp=0x1000;
        pc_story_failure_trace(failure_original,0x681c0);
        CHECK(failure_original_calls==1 && g_esp==0x1004 &&
            WORD_AT(0x7de30c)==8 && WORD_AT(0x7de45c)==0x10000);
        load_probe_enabled=0;g_esp=0x1000;
        pc_story_failure_trace(failure_original,0x67450);
        CHECK(failure_original_calls==2 && g_esp==0x1004);
        load_probe_enabled=1;WORD_AT(0x76b1a4)=15;
        WORD_AT(0x7de30c)=7;WORD_AT(0x7de45c)=0;
        WORD_AT(0x790950)=2;WORD_AT(0x7b0c48)=0x6000;
        WORD_AT(0x6114)=16;WORD_AT(0x7698)=16;
        memcpy((uint8_t *)memory+0x7de400,config,0xa0);
        g_esp=0x1000;pc_story_network_frame(frame_original);
        CHECK(context_spawns==2 && failure_original_calls==3 && g_esp==0x1004);
        CHECK(WORD_AT(0x6114)==2 && WORD_AT(0x7698)==2);
        WORD_AT(0x6114)=16;WORD_AT(0x7698)=16;
        g_esp=0x1000;pc_story_network_frame(frame_original);
        CHECK(context_spawns==2 && failure_original_calls==4); /* no resurrection */
        /* Remote replication may activate slot0 before guest startup. This
           must not suppress the single original spawn attempt for slot1. */
        WORD_AT(0x76b1a4)=10;pc_story_network_activate();WORD_AT(0x76b1a4)=15;
        const uint32_t saved_port=WORD_AT(0x6004);WORD_AT(0x6004)=UINT32_MAX;story_start_placed=1;
        WORD_AT(0x6114)=2;WORD_AT(0x7504)=0x1234;WORD_AT(0x7698)=16;g_esp=0x1000;
        pc_story_network_frame(frame_original);
        CHECK(context_spawns==3 && WORD_AT(0x6114)==2 && WORD_AT(0x7698)==2);
        CHECK(WORD_AT(0x7504)==0x1234); /* retain active remote's cache */
        WORD_AT(0x7698)=16;g_esp=0x1000;pc_story_network_frame(frame_original);
        CHECK(context_spawns==3); /* no retry after later remote inactivity */
        /* A constructor body standing on ground at the world origin is already
           state2, not falling state4. The owner still needs its authored start. */
        WORD_AT(0x6004)=0;const uint32_t remote_port=WORD_AT(0x7588);WORD_AT(0x7588)=UINT32_MAX;
        WORD_AT(0x76b1a4)=10;pc_story_network_activate();WORD_AT(0x76b1a4)=15;
        WORD_AT(0x6114)=2;WORD_AT(0x7504)=0x1234;WORD_AT(0x7698)=2;WORD_AT(0x8a88)=0x4321;g_esp=0x1000;
        pc_story_network_frame(frame_original);
        CHECK(context_spawns==4 && WORD_AT(0x7504)==0x7fffffff && WORD_AT(0x8a88)==0x4321);
        g_esp=0x1000;pc_story_network_frame(frame_original);
        CHECK(context_spawns==4); /* one placement per load */
        /* The mission script moves P2 beside P1 in its first update. A guest
           must not run it while the host replica is still at world origin. */
        WORD_AT(0x6004)=UINT32_MAX;WORD_AT(0x7588)=0;
        for(unsigned placed=0;placed<2;placed++) {
            WORD_AT(0x76b1a4)=10;pc_story_network_activate();WORD_AT(0x76b1a4)=15;
            WORD_AT(0x6114)=2;WORD_AT(0x7698)=2;context_spawns_owner=0;
            g_esp=0x1000;pc_story_failure_trace(frame_original,0xd2fd0);
            if(placed) {
                WORD_AT(0x76b180)=1;g_esp=0x1800;WORD_AT(g_esp)=0xd4f7e;WORD_AT(g_esp+4)=0x6000;
                pc_story_network_spawn_pad(pad_original);WORD_AT(0x76b180)=0;
            }
            const unsigned replicas=replica_spawns,owners=context_spawns;
            g_esp=0x1000;pc_story_network_frame(frame_original);
            CHECK(replica_spawns==replicas+!placed && context_spawns==owners+1 && !WORD_AT(0x76b180));
        }
        context_spawns_owner=0;
        /* An authored opening camera never runs online. Its flag must not hide
           the mission from Story scopes; movies and local play keep theirs. */
        const uint32_t camera_flags=WORD_AT(0x7de458),camera_config=WORD_AT(0x7de398),camera_scene=WORD_AT(0x79094c);
        const uint32_t camera_network=WORD_AT(0x76b108);
        WORD_AT(0x79094c)=11;
        for(unsigned kind=0;kind<3;kind++) {
            const uint32_t opening=kind==1?0x60080008u:0x40080008u;
            WORD_AT(0x76b108)=kind==2?0u:1u;WORD_AT(0x7de458)=WORD_AT(0x7de398)=opening;
            g_esp=0x1000;pc_story_failure_trace(frame_original,0xd3c50);
            CHECK(WORD_AT(0x7de458)==(kind?opening:0x00080008u) && WORD_AT(0x7de398)==WORD_AT(0x7de458));
        }
        /* The guest's own second-slot view returns to its player once. The
           remote host has no camera here and must not receive a viewport. */
        WORD_AT(0x76b108)=1;WORD_AT(0x7de458)=0x00080008;const uint32_t view_entity=WORD_AT(0x7598),view_camera=WORD_AT(0x758c);
        WORD_AT(0x758c)=0x3a0000;WORD_AT(0x7598)=0x3a1000;WORD_AT(0x3a107c)=0x3a2000;WORD_AT(0x3a1150)=0x7584;WORD_AT(0x6008)=0;
        for(unsigned frame=0;frame<2;frame++) {
            WORD_AT(0x76b1a4)=10;pc_story_network_activate();WORD_AT(0x76b1a4)=15;
            WORD_AT(0x6114)=2;WORD_AT(0x7698)=2;context_spawns_owner=0;
            g_esp=0x1000;pc_story_network_frame(frame_original);
            CHECK(view_steps==5 && WORD_AT(0x3a02a8)==0x3a1000 && (WORD_AT(0x3a021c)&1u));
        }
        context_spawns_owner=0;WORD_AT(0x7598)=view_entity;WORD_AT(0x758c)=view_camera;
        WORD_AT(0x7de458)=camera_flags;WORD_AT(0x7de398)=camera_config;WORD_AT(0x79094c)=camera_scene;WORD_AT(0x76b108)=camera_network;
        WORD_AT(0x6004)=saved_port;WORD_AT(0x7588)=remote_port;

        /* Missing extra authored start reuses original slot0 pad lookup,
           without changing slot/ownership; a valid P2 pad supplies adjacent starts. */
        WORD_AT(0x79094c)=4;WORD_AT(0x790950)=4;const uint32_t extra=0x6000+3*0x1584;
        WORD_AT(extra)=3;WORD_AT(extra+4)=0x55;
        g_esp=0x1800;WORD_AT(g_esp+4)=extra;
        pc_story_network_spawn_pad(pad_original);
        CHECK(g_eax==UINT32_MAX && g_esp==0x1804 && pad_fallbacks==0);
        CHECK(WORD_AT(extra)==3 && WORD_AT(extra+4)==0x55);
        pad_original_result=88;g_esp=0x1800;pc_story_network_spawn_pad(pad_original);
        CHECK(g_eax==0x7f03 && pad_fallbacks==0);
        pad_original_result=UINT32_MAX;WORD_AT(0x76b1a4)=12;
        g_esp=0x1800;pc_story_network_spawn_pad(pad_original);
        CHECK(g_eax==UINT32_MAX && pad_fallbacks==0);
        WORD_AT(0x76b1a4)=15;online_mode=PC_ONLINE_ARCADE;
        g_esp=0x1800;pc_story_network_spawn_pad(pad_original);
        CHECK(g_eax==UINT32_MAX && pad_fallbacks==0);
        online_mode=PC_ONLINE_STORY;WORD_AT(0x790950)=2;
        WORD_AT(0x79094c)=4;g_esp=0x1800;WORD_AT(g_esp)=0x123456;
        pc_story_network_script_trace(script_original,0xd4b00);
        CHECK(script_original_calls==1 && g_esp==0x1804 && g_eax==19);
        CHECK(WORD_AT(0x6114)==256 && (WORD_AT(0x7de45c)&0x2000000));
        /* The Arcade reconciliation must not delete authored Story NPCs.
           Ordinary script/death removals, non-Story and lobby paths still run. */
        WORD_AT(0x74c37c)=6;g_esp=0x1800;WORD_AT(g_esp)=0x355ea4;
        pc_story_network_character_remove(remove_character_original);
        CHECK(WORD_AT(0x74c37c)==6 && !removed_characters && g_esp==0x1804);
        g_esp=0x1800;WORD_AT(g_esp)=0x15c490;
        pc_story_network_character_remove(remove_character_original);
        CHECK(WORD_AT(0x74c37c)==5 && removed_characters==1 && g_esp==0x1804);
        g_esp=0x1800;WORD_AT(g_esp)=0x355ea4;online_mode=PC_ONLINE_ARCADE;
        pc_story_network_character_remove(remove_character_original);
        CHECK(WORD_AT(0x74c37c)==4 && removed_characters==2 && g_esp==0x1804);
        g_esp=0x1800;online_mode=PC_ONLINE_STORY;WORD_AT(0x76b1a4)=12;WORD_AT(0x79094c)=101;
        pc_story_network_character_remove(remove_character_original);
        CHECK(WORD_AT(0x74c37c)==3 && removed_characters==3 && g_esp==0x1804);
        /* Preserve loading characters even before the active scene/config
           changes from the lobby, and then through network phase14. */
        story_context_start_pending=1;g_esp=0x1800;
        pc_story_network_character_remove(remove_character_original);
        CHECK(WORD_AT(0x74c37c)==3 && removed_characters==3 && g_esp==0x1804);
        story_context_start_pending=0;WORD_AT(0x79094c)=4;WORD_AT(0x76b1a4)=14;g_esp=0x1800;
        pc_story_network_character_remove(remove_character_original);
        CHECK(WORD_AT(0x74c37c)==3 && removed_characters==3 && g_esp==0x1804);
        WORD_AT(0x76b1a4)=15;
        /* Tracing must preserve the original suspension, never clear it. */
        g_esp=0x1800;pc_story_failure_trace(reset_original,0xd50e0);
        CHECK(script_original_calls==2 && g_esp==0x1804 && g_eax==33);
        CHECK(WORD_AT(0x6114)==2 && (WORD_AT(0x7de45c)&0x2000000));

    }
    {
        /* Guest X opens only its own Progress; Y cannot reach host settings. */
        WORD_AT(0x76b140)=2;WORD_AT(0x76b1a4)=12;
        WORD_AT(0x2004)=0x4e99d4;WORD_AT(0x202c)=0x3000;
        story_lobby_mission=0;story_lobby_difficulty=0;
        WORD_AT(0x774028)=0x5000;
        next_menu=0;WORD_AT(0x6b94d8)=0x40;call(0x1a8f30);
        CHECK(ready_calls==1);
        CHECK(!next_menu && !story_lobby_lookup(0x2cb090));
        WORD_AT(0x6b94d8)=0x10;call(0x1a8f30);
        CHECK(next_menu==0x523940 && WORD_AT(0x6b94d8)==0x10 && ready_calls==1);
        CHECK(story_lobby_mission==1 && story_lobby_difficulty==2);
        CHECK(WORD_AT(0x2128)==1 && WORD_AT(0x2138)==2 && WORD_AT(0x2148)==0xffffffffu);
        CHECK(!strcmp((char *)(g_xbox_mem_offset+WORD_AT(0x212c)),"Back"));
        CHECK(!strcmp((char *)(g_xbox_mem_offset+WORD_AT(0x213c)),"Player Progress"));
        g_esp=0x1000;WORD_AT(g_esp)=0x1a8ffc;WORD_AT(g_esp+8)=0x14b;
        WORD_AT(g_esp+24)=0x197890;
        CHECK(pc_story_lobby_button(header_original));
        WORD_AT(0x1008)=0x4000;WORD_AT(0x4014)=0x14b;story_lobby_mission=4;
        call(STORY_BUILD_CB);CHECK(header_mission==4 && WORD_AT(0x4014)==0x14b);

    }
#endif
#ifdef _WIN32
    {
        const float bounds[4]={100,100,500,400};
        memcpy((uint8_t *)memory+0x7000,bounds,sizeof bounds);
        story_body_menu=0x2000;story_body_rect=0x7000;story_lobby_mission=1;
        WORD_AT(0x4d1ad0+0x44)=22;g_esp=0x1800;WORD_AT(g_esp)=0x199650;
        const unsigned old_calls=failure_original_calls;
        pc_story_lobby_details(frame_original);
        CHECK(briefing_draws==1 && g_esp==0x1804 && failure_original_calls==old_calls);
        /* Metadata uses localized mission year and counts actual occupied slots,
           including a sparse roster; scoped font/stack state must be restored. */
        story_lobby_mission=0;story_lobby_difficulty=2;
        WORD_AT(0x4d1ac0)=33;strcpy((char *)memory+0xd000,"2401");
        for(unsigned i=0;i<16;i++)WORD_AT(0x77728c+i*0x124)=0;
        WORD_AT(0x77728c)=1;WORD_AT(0x77728c+3*0x124)=1;
        const float unit=1.f;memcpy(&WORD_AT(0x7e7270),&unit,4);memcpy(&WORD_AT(0x7e7280),&unit,4);
        g_esp=0x1804;story_lobby_status(0x2000,0x7000,0x1800);
        CHECK(status_draws==1 && g_esp==0x1804);
        CHECK(WORD_AT(0x7e7270)==0x3f800000 && WORD_AT(0x7e7280)==0x3f800000);
        story_lobby_difficulty=3;story_lobby_status(0x2000,0x7000,0x1800);
        CHECK(status_draws==1 && g_esp==0x1804);
        g_esp=0x1800;WORD_AT(g_esp)=0x199700;pc_story_lobby_details(frame_original);
        CHECK(briefing_draws==1 && failure_original_calls==old_calls+1);
        /* Outgoing phase10 still renders Story, but owns no lobby controls.
           A collapsed transition rectangle must never call Arcade layout. */
        story_lobby_difficulty=2;story_lobby_mission=1;
        WORD_AT(0x79094c)=101;WORD_AT(0x76b1a4)=10;
        for(unsigned role=1;role<=2;role++) {
            WORD_AT(0x76b140)=role;
            CHECK(story_lobby_rendering() && !story_lobby_member());
            g_esp=0x1800;WORD_AT(g_esp+4)=0x4000;
            WORD_AT(0x4004)=role==1?0x4e99c4:0x4e99d4;
            CHECK(story_lobby_lookup(STORY_BUILD_CB)==story_lobby_header);
            CHECK(story_lobby_lookup(STORY_BODY_CB)==story_lobby_body);
            CHECK(!story_lobby_lookup(0x1a8d30) && !story_lobby_lookup(0x1a8f30));
            WORD_AT(g_esp)=0x199650;pc_story_lobby_details(frame_original);
            CHECK(g_esp==0x1804 && failure_original_calls==old_calls+1);
        }
        const float collapsed[4]={100,100,110,110};
        memcpy((uint8_t *)memory+0x7000,collapsed,sizeof collapsed);
        g_esp=0x1800;WORD_AT(g_esp)=0x199650;
        pc_story_lobby_details(frame_original);
        CHECK(g_esp==0x1804 && failure_original_calls==old_calls+1);
        online_mode=PC_ONLINE_ARCADE;g_esp=0x1800;pc_story_lobby_details(frame_original);
        CHECK(failure_original_calls==old_calls+2);
        online_mode=PC_ONLINE_STORY;WORD_AT(0x76b1a4)=12;
    }
    {
        /* Intro is serialized as an original cinematic config; each guest waits
           for the host's reliable gameplay config instead of advancing alone. */
        online_mode=PC_ONLINE_STORY;WORD_AT(0x76b108)=1;WORD_AT(0x76b140)=1;WORD_AT(0x76b1a4)=11;
        story_lobby_mission=1;story_lobby_difficulty=2;factory_intro=1;
        for(unsigned i=0;i<16;i++)WORD_AT(0x77728c+i*0x124)=i<2?1:0;
        for(unsigned i=0;i<13;i++)WORD_AT(0x4d1ae0+i*0x44)=UINT32_MAX;
        WORD_AT(0x4d1ae0+0x44)=7;((uint8_t *)memory)[0x51fc30+7*36]=24;
        uint8_t *config=(uint8_t *)memory+0x78ad58;
        config[0]=2;config[1]=1;config[4]=0xa9;
        g_esp=0x1800;CHECK(pc_story_network_prepare(0x78ad58));
        CHECK(config[0]==2 && config[1]==1 && config[4]==0xa9 && config[0x54]==24);
        CHECK(WORD_AT(0x78adb0)==0x20000000 && story_pending_stage==0);
        pc_story_network_activate();CHECK(WORD_AT(0x78ad50)==0 && (WORD_AT(0x78ad54)&255)==2);
        memcpy((uint8_t *)memory+0x7de400,config,0xa0);
        WORD_AT(0x79094c)=24;WORD_AT(0x790950)=2;WORD_AT(0x76b1a4)=10;
        g_esp=0x1800;pc_story_network_ready(ready_original);
        CHECK(network_starts==1 && WORD_AT(0x76b1a4)==15 && g_esp==0x1804 && g_eax==17);
        CHECK(WORD_AT(0x790950)==2 && WORD_AT(0x7de458)==0x20000000);
        WORD_AT(0x76b140)=2;WORD_AT(0x76b1a4)=10;
        const unsigned previous=failure_original_calls;
        g_esp=0x1800;pc_story_network_advance(frame_original);
        CHECK(g_esp==0x1804 && failure_original_calls==previous);
        WORD_AT(0x76b140)=1;g_esp=0x1800;pc_story_network_advance(frame_original);
        CHECK(g_esp==0x1804 && failure_original_calls==previous+1);
        memcpy((uint8_t *)memory+0x9000,config,0xa0);
        ((uint8_t *)memory)[0x9000]=1;((uint8_t *)memory)[0x9054]=3;WORD_AT(0x9058)=0x80008;
        g_esp=0x1800;WORD_AT(g_esp)=0x65cdc;
        CHECK(pc_story_network_prepare(0x9000));
        CHECK(((uint8_t *)memory)[0x9000]==2 && ((uint8_t *)memory)[0x9004]==0xa9);
        CHECK(story_broadcasts==1 && story_generation==1 && WORD_AT(0x76b1a4)==10);
        CHECK(g_esp==0x1800 && story_pending_stage==1);
        pc_story_network_activate();CHECK(WORD_AT(0x78ad50)==1);
        WORD_AT(0x76b140)=2;WORD_AT(0x76b1a4)=15;
        CHECK(!pc_story_network_prepare(0x9000) && story_broadcasts==1);
        memcpy((uint8_t *)memory+0x78ad58,(uint8_t *)memory+0x9000,0xa0);
        g_esp=0x1800;WORD_AT(g_esp)=0x2d398d;
        CHECK(pc_story_network_prepare(0x78ad58));
        CHECK(story_pending_stage==1 && story_broadcasts==1);
        pc_story_network_activate();CHECK(WORD_AT(0x78ad50)==1);
        WORD_AT(0x7de458)=0x80008;WORD_AT(0x79094c)=3;
        g_esp=0x1800;pc_story_network_ready(ready_original);
        CHECK(network_starts==2 && WORD_AT(0x790950)==2 && WORD_AT(0x7de458)==0x80008);
        story_context_start_pending=0;g_esp=0x1800;
        pc_story_network_ready(frame_original);
        CHECK(failure_original_calls==previous+2 && g_esp==0x1804);
        WORD_AT(0x790950)=4;g_esp=0x1800;WORD_AT(g_esp+4)=0x80400200;
        pc_story_network_asset(asset_original);
        CHECK(authored_flags==0x200 && WORD_AT(0x1804)==0x80400200 && g_eax==23 && g_esp==0x1804);
        g_esp=0x1800;WORD_AT(g_esp+4)=0x80200200;
        pc_story_network_asset(asset_original);CHECK(authored_flags==0x200200); /* keep solo-only rejection */
        WORD_AT(0x790950)=2;g_esp=0x1800;WORD_AT(g_esp+4)=0x80400100;
        pc_story_network_asset(asset_original);CHECK(authored_flags==0x400100); /* difficulty retained */
        online_mode=PC_ONLINE_ARCADE;g_esp=0x1800;WORD_AT(g_esp+4)=0x80400200;
        pc_story_network_asset(asset_original);CHECK(authored_flags==0x80400200);
        online_mode=PC_ONLINE_STORY;WORD_AT(0x76b108)=1;WORD_AT(0x76b140)=1;
        WORD_AT(0x76b1a4)=15;WORD_AT(0x79094c)=2;WORD_AT(0x7de458)=0x80008;
        ((uint8_t *)memory)[0x7de400]=4;((uint8_t *)memory)[0x7de455]=10;
        WORD_AT(0x7356d8)=0x50000;
        const uint32_t npc=0x50000+4*0xea0;
        WORD_AT(npc)=0x70000;WORD_AT(npc+8)=4;WORD_AT(0x7007c)=npc;
        CHECK(pc_story_network_actor_active(0xd8e5d,4,0x70000));
        WORD_AT(npc)=0;
        CHECK(pc_story_network_actor_active(0xd8e5d,4,0x70000)); /* dormant script, no body yet */
        WORD_AT(npc)=0x71000;
        CHECK(!pc_story_network_actor_active(0xd8e5d,4,0x70000)); /* obsolete prototype */
        WORD_AT(npc)=0x70000;
        CHECK(!pc_story_network_actor_active(0x15c5a3,4,0x70000)); /* controller enumeration */
        CHECK(!pc_story_network_actor_active(0xd8e5d,0,0x70000)); /* human */
        CHECK(!pc_story_network_actor_active(0xd8e5d,32,0x70000)); /* outside actor pool */
        WORD_AT(0x70150)=0x6000;
        CHECK(!pc_story_network_actor_active(0xd8e5d,4,0x70000)); /* must be non-player */
        WORD_AT(0x70150)=0;WORD_AT(0x7007c)=0;
        CHECK(!pc_story_network_actor_active(0xd8e5d,4,0x70000)); /* stale body */
        WORD_AT(0x7007c)=npc;WORD_AT(0x76b140)=2;
        CHECK(pc_story_network_actor_active(0xd8e5d,4,0x70000)); /* later stock gate decides ownership */
        WORD_AT(0x76b1a4)=12;CHECK(!pc_story_network_actor_active(0xd8e5d,4,0x70000));
        WORD_AT(0x76b1a4)=15;online_mode=PC_ONLINE_ARCADE;
        CHECK(!pc_story_network_actor_active(0xd8e5d,4,0x70000));
        online_mode=PC_ONLINE_STORY;WORD_AT(0x76b140)=1;
        ((uint8_t *)memory)[0x7de400]=2;((uint8_t *)memory)[0x7de401]=1;
        WORD_AT(0x790950)=2;WORD_AT(0x7b0c48)=0x6000;WORD_AT(0x7de45c)=0;
        WORD_AT(0x7de30c)=7;story_pending_stage=1;pc_story_network_activate();
        WORD_AT(0x6114)=4;WORD_AT(0x7698)=16;
        for(unsigned slot=0;slot<2;slot++) {
            CHECK(WORD_AT(0x777288+slot*0x124)==1 && ((uint8_t *)memory)[0x7de424+slot]==1);
        }
        const unsigned spawns_before=context_spawns;
        g_esp=0x1800;pc_story_network_frame(frame_original);
        CHECK(context_spawns==spawns_before+2 && WORD_AT(0x6114)==2 && WORD_AT(0x7698)==2);
        WORD_AT(0x6114)=4;g_esp=0x1800;pc_story_network_frame(frame_original);
        CHECK(context_spawns==spawns_before+2); /* initial load only */
    }
    {
        /* Every mission and peer resolves slot0 as local P1 and slots1..3
           as local P2, including checkpoint starts. Ownership/cache survive. */
        static const unsigned scenes[13]={2,4,18,11,1,17,6,22,5,14,9,26,81};
        pad_local_contract=1;
        for(unsigned mission=0;mission<13;mission++) for(unsigned count=2;count<=4;count++)
        for(unsigned role=1;role<=2;role++) for(unsigned checkpoint=0;checkpoint<=1;checkpoint++) {
            online_mode=PC_ONLINE_STORY;story_lobby_mission=mission;story_pending_stage=1;
            WORD_AT(0x76b108)=1;WORD_AT(0x76b140)=role;WORD_AT(0x76b1a4)=15;
            WORD_AT(0x79094c)=scenes[mission];WORD_AT(0x7de458)=0x80008;
            ((uint8_t *)memory)[0x7de455]=10;WORD_AT(0x790950)=count;WORD_AT(0x7b0c48)=0x6000;
            story_checkpoint=checkpoint;story_rejoin_pose_valid=0;
            for(unsigned slot=0;slot<count;slot++) {
                const uint32_t context=0x6000+slot*0x1584;
                WORD_AT(context)=slot;WORD_AT(context+4)=0x55;WORD_AT(context+0x1504)=0x1234;
                WORD_AT(0x6b988c)=1;g_esp=0x1800;WORD_AT(g_esp+4)=context;
                pc_story_network_spawn_pad(pad_original);
                CHECK(g_eax==(slot>=2u?0x7f00u+slot:(checkpoint?9000u:8000u)+(slot?1u:0u)) && g_esp==0x1804);
                CHECK(WORD_AT(context)==slot && WORD_AT(context+4)==0x55 &&
                      WORD_AT(context+0x1504)==0x1234 && WORD_AT(0x6b988c)==1);
            }
        }
        pad_local_contract=0;story_checkpoint=0;story_extra_pad_storage=0xa000;
        /* Initial extras inherit P2 metadata beside its unchanged start.
           Rejoin below retains its exact validated pose for every guest. */
        const float position[3]={10.f,20.f,30.f};
        memset((uint8_t *)memory+0x78000,0x5a,32);
        memcpy((uint8_t *)memory+0x7800c,position,12);
        for(unsigned slot=1;slot<4;slot++) {
            g_esp=0x1800;WORD_AT(g_esp+4)=0x7f00+slot;
            pc_story_network_start_record(frame_original);
            const uint32_t target=0xa000+(slot-1)*32;
            float p[3];memcpy(p,(uint8_t *)memory+target+12,12);
            CHECK(g_eax==target && g_esp==0x1804 && p[0]==10.f+(slot==2?-1.25f:slot==3?1.25f:0.f) &&
                  p[1]==20.f && p[2]==30.f+(slot>=2?2.f:0.f) && WORD_AT(target+4)==0x5a5a5a5a);
        }
        story_rejoin_pose_valid=1;story_rejoin_position[0]=100.f;
        story_rejoin_position[1]=200.f;story_rejoin_position[2]=300.f;story_rejoin_heading=1.5f;
        for(unsigned slot=1;slot<4;slot++) {
            g_esp=0x1800;WORD_AT(g_esp+4)=0x7f00+slot;pc_story_network_start_record(frame_original);
            float joined_pad[4];memcpy(joined_pad,(uint8_t *)memory+0xa00c+(slot-1)*32,sizeof joined_pad);
            CHECK(joined_pad[0]==100.f && joined_pad[1]==200.f && joined_pad[2]==300.f && joined_pad[3]==1.5f);
        }
        story_rejoin_pose_valid=0;
        float original_x;memcpy(&original_x,(uint8_t *)memory+0x7800c,4);CHECK(original_x==10.f);
        g_esp=0x1800;WORD_AT(g_esp+4)=0x7f03;pc_story_network_start_tag(start_tag_original);
        CHECK(g_eax==1001 && g_esp==0x1804 && WORD_AT(0x1804)==0x7f03);
        g_esp=0x1800;WORD_AT(g_esp+4)=0xa040;pc_story_network_start_index(frame_original);
        CHECK(g_eax==0x7f03 && g_esp==0x1804);
    }

    {
        online_mode=PC_ONLINE_STORY;WORD_AT(0x76b108)=1;WORD_AT(0x76b140)=1;
        WORD_AT(0x76b1a4)=15;WORD_AT(0x79094c)=2;WORD_AT(0x7de458)=0x80008;
        uint8_t *config=(uint8_t *)memory+0x7de400;
        config[0]=2;config[0x54]=2;config[0x55]=10;config[0x56]=2;config[0x99]=7;
        WORD_AT(0x7356d8)=0x50000;WORD_AT(0x774028)=0x30000;story_npc_reset();
        g_esp=0x1800;for(unsigned i=1;i<=10;i++)WORD_AT(g_esp+i*4)=0;
        WORD_AT(g_esp+4)=12;WORD_AT(g_esp+8)=12;WORD_AT(g_esp+12)=2;WORD_AT(g_esp+40)=UINT32_MAX;
        pc_story_network_npc_constructor(npc_constructor_original);
        CHECK(g_esp==0x1804 && g_eax==0x70000 && story_npc_constructors[2].valid && story_npc_kinds[12]);
        WORD_AT(0x70034)=5;
        const unsigned wire_before=npc_send_calls;
        g_esp=0x1800;WORD_AT(g_esp+4)=0x70000;pc_story_network_npc_spawn(npc_spawn_original);
        CHECK(g_esp==0x1804 && g_eax==0x55 && npc_send_calls==wire_before+2);
        CHECK(npc_base_size==sizeof(StoryNpcBaseMessage)+4 && npc_pose_size==sizeof(StoryNpcPoseMessage)+4);
        StoryNpcSpawn packet=npc_captured_spawn();
        CHECK(packet.primary_room==5);
        CHECK(story_npc_valid(&packet) && packet.slot==2 && packet.first==12 && packet.serial==1 &&
              packet.present && packet.in_roster && packet.network_id==59 && packet.pose_present &&
              packet.pose.clip==42 && packet.pose.next_clip==43 && packet.pose.clip_channels[0]==.25f);
        g_esp=0x1900;WORD_AT(g_esp)=0x35cfed;WORD_AT(g_esp+4)=0x1e;
        WORD_AT(g_esp+12)=0x80000;((uint8_t *)memory)[0x80004]=2;g_ebx=11;
        const unsigned originals_before=failure_original_calls;
        pc_story_network_npc_send(frame_original);
        CHECK(g_eax==1 && g_esp==0x1904 && failure_original_calls==originals_before);
        const uint32_t actor=0x50000+2*0xea0;
        WORD_AT(0x7de318)=10;g_esp=0x1800;story_npc_pending_frame();
        CHECK(npc_send_calls==wire_before+4 && g_esp==0x1800);
        StoryNpcSpawn state=npc_captured_spawn();CHECK(state.serial==2 && state.present && state.in_roster);
        story_npc_pending_frame();CHECK(npc_send_calls==wire_before+4);
        WORD_AT(0x7de318)=11;story_npc_pending_frame();CHECK(npc_send_calls==wire_before+6);
        WORD_AT(0x74c37c)=2;WORD_AT(0x7de318)=16;story_npc_pending_frame();state=npc_captured_spawn();
        CHECK(npc_send_calls==wire_before+8 && state.present && !state.in_roster);
        WORD_AT(actor)=0;WORD_AT(0x7de318)=22;story_npc_pending_frame();state=npc_captured_spawn();
        CHECK(npc_send_calls==wire_before+9 && !state.present && !state.pose_present);
        WORD_AT(0x76b1a4)=10;WORD_AT(0x7de318)=28;story_npc_pending_frame();
        CHECK(npc_send_calls==wire_before+9);WORD_AT(0x76b1a4)=15;
        WORD_AT(actor)=0;WORD_AT(0x74c37c)=2;WORD_AT(0x7a3580)=0x50000;WORD_AT(0x7a3584)=0x50ea0;
        WORD_AT(0x76b140)=2;WORD_AT(0x774040)=0;WORD_AT(0x31000)=0;
        npc_deliver(&packet,2);CHECK(npc_ctor_calls==0 && !story_npc_fresh[2]);
        npc_deliver(&packet,1);
        CHECK(g_esp==0x1804 && g_eax==0 && npc_ctor_calls==1 && npc_refreshes==1);
        CHECK(!memcmp(npc_constructor_position,packet.position,sizeof packet.position) &&
              !memcmp(npc_constructor_position+3,&packet.heading,sizeof packet.heading) &&
              npc_constructor_variant==packet.variant && packet.variant>=0);
        CHECK(WORD_AT(actor)==0x72000 && WORD_AT(0x72230)==59 && WORD_AT(0x72258)==7 &&
              WORD_AT(actor+0x84)==5 && WORD_AT(0x74c37c)==3);
        float health,pos;memcpy(&health,&WORD_AT(0x721cc),4);memcpy(&pos,&WORD_AT(0x72064),4);
        CHECK(health==20.f && pos==3.f && npc_primary_room==5 && WORD_AT(0x72034)==5 && npc_pose_calls==1 && npc_last_pose.clip==42);
        CHECK(pc_story_network_replica(0x72000));WORD_AT(0x721a8)=0;
        /* Frozen replicas follow remote-human presentation eligibility across
           room boundaries, before the engine allocates current-frame bones. */
        WORD_AT(0x7b0ce0)=1;WORD_AT(0x7200c)=0x80000000;WORD_AT(0x72010)=0x40000000;
        story_npc_visibility_prepare();CHECK(WORD_AT(0x7200c)==0x80000001 && WORD_AT(0x72010)==0x40000001);
        WORD_AT(0x72258)=8;WORD_AT(0x7200c)=0;story_npc_visibility_prepare();CHECK(!WORD_AT(0x7200c));
        WORD_AT(0x72258)=7;WORD_AT(0x76b140)=1;story_npc_visibility_prepare();CHECK(!WORD_AT(0x7200c));
        WORD_AT(0x76b140)=2;
        /* Unactivated guest-only scene placeholders must not collide or take
           hits. Keep their object/model so later host activation can reuse it. */
        const uint32_t dormant=0x50000+3*0xea0;
        WORD_AT(dormant)=0x74800;WORD_AT(0x7487c)=dormant;
        WORD_AT(0x74820)=8;WORD_AT(0x74828)=0x40100078;
        story_npc_pending_frame();CHECK(WORD_AT(0x74828)==0x40100008 && WORD_AT(dormant)==0x74800);
        WORD_AT(0x74828)=0x40100079;story_npc_pending_frame();CHECK(WORD_AT(0x74828)==0x40100079);
        WORD_AT(dormant)=0;
        CHECK(pc_story_network_replica_bounds(0x72000));float bound;memcpy(&bound,&WORD_AT(0x721a8),4);CHECK(bound==.25f);
        WORD_AT(0x72258)=8;CHECK(!pc_story_network_replica(0x72000));WORD_AT(0x72258)=7;
        WORD_AT(0x72150)=0x6000;CHECK(!pc_story_network_replica(0x72000));WORD_AT(0x72150)=0;
        npc_deliver(&packet,3);CHECK(npc_ctor_calls==1 && npc_refreshes==1 && WORD_AT(0x74c37c)==3);
        StoryNpcSpawn bad=packet;bad.serial=2;bad.primary_room=214;npc_deliver(&bad,3);CHECK(npc_refreshes==1);
        bad=packet;bad.serial=2;bad.health=NAN;npc_deliver(&bad,3);CHECK(npc_refreshes==1);
        bad=packet;bad.serial=2;bad.pose.clip_channels[0]=NAN;npc_deliver(&bad,3);CHECK(npc_refreshes==1);
        bad=packet;bad.serial=2;bad.bounds_radius[0]=-1.f;npc_deliver(&bad,3);CHECK(npc_refreshes==1);
        WORD_AT(0x31000)=1;npc_deliver(&packet,3);CHECK(npc_refreshes==1);WORD_AT(0x31000)=0;
        StoryNpcSpawn queued=packet;queued.serial=2;queued.position[0]=7.f;
        queued.bounds_center[0]=1.25f;queued.bounds_radius[0]=2.5f;
        WORD_AT(0x76b1a4)=10;npc_deliver(&queued,3);CHECK(story_npc_fresh[2] && npc_refreshes==1);
        WORD_AT(0x76b1a4)=15;story_npc_pending_frame();memcpy(&pos,&WORD_AT(0x72064),4);
        CHECK(!story_npc_fresh[2] && npc_refreshes==2 && pos==7.f);
        CHECK(npc_refresh_center==1.25f && npc_refresh_radius==2.5f);
        npc_deliver(&packet,3);CHECK(npc_refreshes==2);
        StoryNpcSpawn other=queued;queued.serial=3;other.serial=3;other.position[0]=11.f;
        npc_deliver(&queued,1);npc_deliver(&other,2);CHECK(npc_refreshes==2); /* no mixed snapshots */
        npc_deliver(&other,1);CHECK(npc_refreshes==3);
        /* Reusing the same actor kind for a new host body must discard stale
           model/room state. A serial-only refresh of the same body must not. */
        other.serial=4;other.spawn=8;other.script_id=0;npc_deliver(&other,3);CHECK(!WORD_AT(0x72060));
        CHECK(npc_ctor_calls==2 && npc_removed==1 && npc_refreshes==4 && WORD_AT(0x72258)==8);
        npc_deliver(&packet,3);CHECK(npc_ctor_calls==2 && WORD_AT(0x72258)==8);
        /* Mission scripts can name a body after its first snapshot. Register
           that late name once; it is the key of the original name lookup. */
        const unsigned names_before=npc_names;
        queued=other;queued.serial=5;queued.health=0;queued.in_roster=0;queued.script_id=0x44503031u;
        npc_deliver(&queued,3);CHECK(WORD_AT(0x72060)==0x44503031u && npc_names==names_before+1);CHECK(WORD_AT(actor)==0x72000 && WORD_AT(0x74c37c)==2 && npc_removed==1);
        CHECK(pc_story_network_replica(0x72000));npc_deliver(&queued,3);CHECK(npc_removed==1);
        /* Roster removal is not world removal: retain the host's corpse until
           its explicit absence, even across subsequent dead-body snapshots. */
        queued.serial=6;npc_deliver(&queued,3);CHECK(WORD_AT(actor)==0x72000 && npc_ctor_calls==2 && npc_removed==1);
        CHECK(npc_names==names_before+1);
        for(unsigned hand=0;hand<2;hand++) {
            const uint32_t record=actor+0xa4+hand*0x130,model=0x73000+hand*0x400;
            WORD_AT(record+0xe8)=model;WORD_AT(record+0xec)=actor;
            WORD_AT(model+0x7c)=record;WORD_AT(model+0x28)=1;
        }
        WORD_AT(0x732a10)=8;WORD_AT(0x732d18)=0;
        WORD_AT(0x72020)=8;WORD_AT(0x72004)=0x76000;WORD_AT(0x760d4)=74;
        WORD_AT(actor+0xbf0)=0;WORD_AT(actor+0x74)=0x12345;
        queued.serial=7;queued.present=0;queued.pose_present=0;memset(&queued.pose,0,sizeof queued.pose);
        npc_deliver(&queued,3);CHECK(!WORD_AT(actor) && npc_removed==2 && !pc_story_network_replica(0x72000));
        CHECK(npc_weapons_removed==2 && !WORD_AT(actor+0x18c) && !WORD_AT(actor+0x2bc));
        CHECK(npc_corpse_copies==1 && WORD_AT(0x75020)==0x1000);
        CHECK(!WORD_AT(actor+0xbf0) && WORD_AT(actor+0x74)==0x12345);
        npc_deliver(&queued,3);CHECK(npc_corpse_copies==1); /* reliable replay is idempotent */
        WORD_AT(0x732a10)=0;
        /* Two UDP ticks interleave: neither half may erase the other tick.
           A still newer incomplete pose must not discard queued complete state. */
        StoryNpcSpawn interleaved=other;interleaved.serial=8;
        StoryNpcSpawn newer=interleaved;newer.serial=9;newer.position[0]=19.f;
        npc_deliver(&interleaved,1);npc_deliver(&newer,1);
        npc_deliver(&interleaved,2);CHECK(story_npc_seen_serial[2]==8);
        npc_deliver(&newer,2);CHECK(story_npc_seen_serial[2]==9);
        WORD_AT(0x76b1a4)=10;interleaved.serial=10;npc_deliver(&interleaved,3);
        newer.serial=11;npc_deliver(&newer,2);
        CHECK(story_npc_fresh[2] && story_npc_pending[2].serial==10);
        WORD_AT(0x76b1a4)=15;story_npc_pending_frame();CHECK(story_npc_seen_serial[2]==10);
        npc_deliver(&newer,1);CHECK(story_npc_seen_serial[2]==11);
        newer.camo.flags=0x01000010;newer.camo.fade_phase=1;
        newer.camo.fade_values[2]=.5f;newer.camo.cycle_phase=1;
        newer.camo.cycle_values[0]=4.f;newer.camo.cycle_values[1]=.25f;
        newer.serial=12;newer.cloak_flags=0x200000;newer.cloak_phase=2;
        newer.cloak_values[0]=.25f;newer.cloak_values[1]=.75f;newer.cloak_values[2]=2.f;
        WORD_AT(actor+0xc6c)=0x100;npc_deliver(&newer,3);
        CHECK(WORD_AT(actor+0xc6c)==0x01200110 && WORD_AT(actor+0xde4)==2 && WORD_AT(actor+0xde8)==0x3e800000);
        CHECK(WORD_AT(actor+0xc6c)==0x01200110 && WORD_AT(actor+0xc88)==1);
        CHECK(WORD_AT(actor+0xca8)==1 && WORD_AT(actor+0xcac)==0x40800000);
        newer.serial=13;newer.cloak_flags=0;memset(&newer.camo,0,sizeof newer.camo);
        npc_deliver(&newer,3);CHECK(WORD_AT(actor+0xc6c)==0x100);
        StoryNpcSpawn ragged=newer;ragged.serial=14;ragged.pose_present=3;ragged.pose.clip=229;
        ragged.health=0;ragged.ragdoll.kind=4;ragged.ragdoll.count=3;
        for(unsigned i=0;i<3;i++) {PcRigidBodyState *r=ragged.ragdoll.parts+i;
            r->present=1;r->rotation[0]=r->rotation[4]=r->rotation[8]=1;r->position[1]=(float)i;}
        npc_deliver(&ragged,3);CHECK(story_npc_seen_serial[2]==13 && !npc_rag_applies);
        for(unsigned pass=0;pass<3;pass++) {
            unsigned i=2-pass;
            StoryNpcRagMessage r={STORY_NPC_RAG_MAGIC,ragged.match,ragged.slot,ragged.serial,story_npc_checksum(&ragged),i,{0}};
            const size_t offset=i*208u,bytes=sizeof ragged.ragdoll-offset<208u?sizeof ragged.ragdoll-offset:208u;
            memcpy(r.bytes,(uint8_t *)&ragged.ragdoll+offset,bytes);
            memcpy((uint8_t *)memory+0x90000,&r,sizeof r);
            story_npc_receive_part(0x90000,sizeof r);
            if(pass<2)CHECK(!npc_rag_applies && story_npc_seen_serial[2]==13);
        }
        CHECK(npc_rag_applies==1 && story_npc_seen_serial[2]==14 && npc_last_pose.clip==229);

        /* A mesh loaded by this scene needs no earlier guest NPC instance.
           An unknown/unloaded kind remains queued; a retired recorded body is
           rebuilt without calling a destructor on reused local storage. */
        newer.serial=15;story_npc_kinds[12]=0;WORD_AT(actor)=0;
        WORD_AT(0x53a3d0+12*48)=7;*(int16_t *)((uint8_t *)memory+0x78b860+7*2)=-1;
        npc_deliver(&newer,3);CHECK(story_npc_seen_serial[2]==14 && story_npc_fresh[2]);
        *(int16_t *)((uint8_t *)memory+0x78b860+7*2)=0;WORD_AT(0x791d4c)=0x200000;
        story_npc_pending_frame();CHECK(story_npc_seen_serial[2]==15);
        const unsigned constructors=npc_ctor_calls,removed=npc_removed;
        WORD_AT(actor+0x18c)=0x73000;WORD_AT(actor+0x190)=actor;
        WORD_AT(0x7307c)=actor+0xa4;WORD_AT(0x73028)=1;
        WORD_AT(0x72028)|=0x80000000;newer.serial=16;
        npc_deliver(&newer,3);CHECK(npc_ctor_calls==constructors+1 && npc_removed==removed);
        CHECK(npc_weapons_removed==3 && !WORD_AT(actor+0x18c));
        story_npc_kinds[12]=1;
        /* Speech events survive duplicate/reordered delivery, wait for body
           creation and execute cosmetic APIs without a foreign script handle. */
        story_dialogue_reset();WORD_AT(0x7de30c)=7;
        StoryDialogue speech={STORY_DIALOGUE_MAGIC,story_npc_match(),1,2,8,0x1234,0x4000};
        memcpy((uint8_t *)memory+0x32000,&speech,sizeof speech);
        WORD_AT(0x31000)=1;story_dialogue_receive(0x31000,0x32000,0x1e,sizeof speech);
        CHECK(!story_dialogue_count);WORD_AT(0x31000)=0;
        story_dialogue_receive(0x31000,0x32000,0x1e,sizeof speech);
        story_dialogue_receive(0x31000,0x32000,0x1e,sizeof speech);CHECK(story_dialogue_count==1);
        WORD_AT(actor+0xe90)=0x180000;story_dialogue_frame();CHECK(dialogue_plays==1 && dialogue_lips==1 && !story_dialogue_count);
        speech.serial=3;speech.spawn=9;memcpy((uint8_t *)memory+0x32000,&speech,sizeof speech);
        story_dialogue_receive(0x31000,0x32000,0x1e,sizeof speech);story_dialogue_frame();CHECK(story_dialogue_count==1 && dialogue_plays==1);
        WORD_AT(0x72258)=9;story_dialogue_frame();CHECK(!story_dialogue_count && dialogue_plays==2);
        speech.serial=2;speech.spawn=8;memcpy((uint8_t *)memory+0x32000,&speech,sizeof speech);
        story_dialogue_receive(0x31000,0x32000,0x1e,sizeof speech);WORD_AT(0x7de318)+=300;
        story_dialogue_frame();CHECK(!story_dialogue_count && dialogue_plays==2);
        story_dialogue_reset();WORD_AT(actor+0xe90)=0;
        /* Host NPC shots accept targetless fire; only the host may send NPC
           events, and each event is replayed once for its current body. */
        story_shots_reset();WORD_AT(actor)=0x72000;WORD_AT(0x72258)=8;
        StoryShot shot={0};shot.magic=STORY_SHOT_MAGIC;shot.match=story_npc_match();shot.slot=2;
        shot.shot.serial=1;shot.shot.spawn=8;shot.shot.tick=WORD_AT(0x7de318);
        shot.shot.target_slot=UINT32_MAX;shot.shot.weapon=7;
        memcpy((uint8_t *)memory+0x32000,&shot,sizeof shot);WORD_AT(0x31000)=1;
        CHECK(story_shots_receive(0x31000,0x32000,0x1e,sizeof shot));story_shots_frame();CHECK(!story_shot_replays);
        WORD_AT(0x31000)=0;
        CHECK(story_shots_receive(0x31000,0x32000,0x1e,sizeof shot));story_shots_frame();CHECK(!story_shot_replays);
        WORD_AT(actor+0xd4)=7;WORD_AT(actor+0x18c)=0x180000;
        story_shots_frame();CHECK(story_shot_replays==1);
        CHECK(story_shots_receive(0x31000,0x32000,0x1e,sizeof shot));story_shots_frame();CHECK(story_shot_replays==1);
        shot.shot.serial=2;shot.shot.aim[0]=NAN;memcpy((uint8_t *)memory+0x32000,&shot,sizeof shot);
        story_shots_receive(0x31000,0x32000,0x1e,sizeof shot);CHECK(story_shots_seen[2]==1);
        shot.shot.aim[0]=0;shot.shot.weapon=61;WORD_AT(actor+0xd4)=61;WORD_AT(actor+0x18c)=0;
        memcpy((uint8_t *)memory+0x32000,&shot,sizeof shot);
        story_shots_receive(0x31000,0x32000,0x1e,sizeof shot);story_shots_frame();CHECK(story_shot_replays==2);
        WORD_AT(0x76b140)=1;shot.slot=1;shot.shot.aim[0]=0;WORD_AT(0x3103c)=0;
        memcpy((uint8_t *)memory+0x32000,&shot,sizeof shot);
        story_shots_receive(0x31000,0x32000,0x1e,sizeof shot);CHECK(!story_shots_seen[1]);
        WORD_AT(0x3103c)=1;WORD_AT(0x6000+0x1584+4)=UINT32_MAX;
        story_shots_receive(0x31000,0x32000,0x1e,sizeof shot);CHECK(story_shots_seen[1]==2);
        const unsigned before_relay=npc_send_calls;story_shots_frame();CHECK(npc_send_calls==before_relay+1);
        story_shots_frame();CHECK(npc_send_calls==before_relay+1);
        /* New pickup states traverse the same production reliable-message
           dispatcher as NPC snapshots; they never fall through stock spawn. */
        StoryDropState drop;memset(&drop,0,sizeof drop);
        drop.magic=STORY_DROP_MAGIC;drop.match=story_npc_match();drop.slot=28;drop.serial=1;
        drop.present=1;drop.id=91;drop.source=6;drop.weapon=25;drop.ammo[0]=18;drop.quantity[0]=126;
        WORD_AT(0x76b140)=2;story_drop_reset();memcpy((uint8_t *)memory+0x90000,&drop,sizeof drop);
        g_esp=0x1800;WORD_AT(g_esp+4)=0x31000;WORD_AT(g_esp+8)=0x90000;
        WORD_AT(g_esp+12)=0x1e;WORD_AT(g_esp+16)=sizeof drop+4;
        pc_story_network_npc_receive(frame_original);
        CHECK(g_esp==0x1804 && story_drop_fresh[28] && story_drop_pending[28].quantity[0]==126);
        CHECK(failure_original_calls==originals_before);story_drop_reset();
        online_mode=PC_ONLINE_ARCADE;g_esp=0x1800;pc_story_network_npc_receive(frame_original);
        CHECK(g_esp==0x1804 && failure_original_calls==originals_before+1);
    }
    {
        online_mode=PC_ONLINE_STORY;WORD_AT(0x76b108)=1;WORD_AT(0x76b140)=1;
        WORD_AT(0x76b1a4)=15;WORD_AT(0x79094c)=2;WORD_AT(0x7de458)=0x80008;
        uint8_t *config=(uint8_t *)memory+0x7de400;
        config[0]=4;config[0x54]=2;config[0x55]=10;config[0x56]=2;config[0x99]=8;
        WORD_AT(0x7356d8)=0x50000;WORD_AT(0x50008)=0;
        story_lobby_mission=0;story_pending_stage=1;story_loadout_reset();WORD_AT(0x774028)=0x30000;
        g_esp=0x1800;WORD_AT(g_esp)=0x218967;WORD_AT(g_esp+4)=0x50000;
        WORD_AT(g_esp+8)=25;WORD_AT(g_esp+12)=8;
        pc_story_network_loadout_ammo(loadout_ammo_original);
        CHECK(g_eax==9 && g_esp==0x1804 && story_loadout_actor==0x50000);
        g_esp=0x1800;WORD_AT(g_esp)=0x123456;
        pc_story_network_loadout_grant(loadout_grant_original);
        CHECK(!story_loadout_host[0].serial); /* a pickup elsewhere is not this handoff */
        g_esp=0x1800;WORD_AT(g_esp)=0x21896f;
        pc_story_network_loadout_grant(loadout_grant_original);
        CHECK(g_eax==11 && g_esp==0x1804 && story_loadout_host[0].serial==1 &&
              story_loadout_host[0].mask==14 && story_loadout_host[0].magazines==8);
        const unsigned sent_before=npc_send_calls;
        WORD_AT(0x50094)=0;g_esp=0x1800;WORD_AT(0x7de318)=10;story_loadout_frame();
        StoryLoadout grant_only;memcpy(&grant_only,npc_sent+4,sizeof grant_only);
        CHECK(!grant_only.equipped && npc_send_calls==sent_before+1);
        WORD_AT(0x50094)=25;story_loadout_frame();
        CHECK(npc_send_calls==sent_before+2 && npc_sent_size==sizeof(StoryLoadout)+4 && g_esp==0x1800);
        StoryLoadout wire;memcpy(&wire,npc_sent+4,sizeof wire);CHECK(story_loadout_valid(&wire));
        story_loadout_frame();WORD_AT(0x7de318)=69;story_loadout_frame();
        CHECK(npc_send_calls==sent_before+2);
        WORD_AT(0x7de318)=70;story_loadout_frame();CHECK(npc_send_calls==sent_before+3);
        WORD_AT(0x76b140)=2;WORD_AT(0x774040)=0;WORD_AT(0x31000)=0;
        memcpy((uint8_t *)memory+0x90000,&wire,sizeof wire);
        WORD_AT(0x31000)=1;CHECK(story_loadout_receive(0x31000,0x90000,0x1e,sizeof wire+4));
        CHECK(!story_loadout_pending[0].serial); /* guest sender rejected */
        WORD_AT(0x31000)=0;story_loadout_receive(0x31000,0x90000,0x1e,sizeof wire-1);
        CHECK(!story_loadout_pending[0].serial);
        StoryLoadout malformed=wire;malformed.magazines=0;
        memcpy((uint8_t *)memory+0x90000,&malformed,sizeof wire);
        story_loadout_receive(0x31000,0x90000,0x1e,sizeof wire+4);CHECK(!story_loadout_pending[0].serial);
        memcpy((uint8_t *)memory+0x90000,&wire,sizeof wire);
        g_esp=0x1800;WORD_AT(g_esp+4)=0x31000;WORD_AT(g_esp+8)=0x90000;
        WORD_AT(g_esp+12)=0x1e;WORD_AT(g_esp+16)=sizeof wire+4;
        WORD_AT(0x76b1a4)=10;pc_story_network_npc_receive(frame_original);
        CHECK(g_esp==0x1804 && story_loadout_pending[0].serial==wire.serial);
        story_loadout_frame();CHECK(!loadout_grants); /* loading waits */
        const uint32_t contexts=0x6000,pool=0x50000;WORD_AT(0x7b0c48)=contexts;
        WORD_AT(contexts+0x1584+4)=UINT32_MAX;
        for(unsigned slot=2;slot<4;slot++) {
            const uint32_t context=contexts+slot*0x1584,actor=pool+slot*0xea0;
            WORD_AT(context)=slot;WORD_AT(context+4)=slot==2?0:UINT32_MAX;WORD_AT(context+0x114)=2;
            const uint32_t entity=0x73000+(slot-2)*0x300;
            WORD_AT(actor)=entity;WORD_AT(actor+8)=slot;WORD_AT(entity+0x7c)=actor;
            WORD_AT(entity+0x150)=context;WORD_AT(context+0x14)=entity;
            ((uint8_t *)memory)[actor+0x54c+25]=0;
        }
        story_loadout_pending[0]=grant_only;
        WORD_AT(0x76b1a4)=15;g_esp=0x1800;story_loadout_frame();CHECK(!loadout_ammo && !loadout_grants);
        story_loadout_pending[0]=wire;story_loadout_frame();
        CHECK(loadout_ammo==8 && loadout_grants==1 && loadout_selections==1 && g_esp==0x1800);
        story_loadout_receive(0x31000,0x90000,0x1e,sizeof wire+4);story_loadout_frame();
        CHECK(loadout_ammo==8 && loadout_grants==1); /* no reliable replay refill */
        WORD_AT(contexts+2*0x1584+4)=UINT32_MAX;WORD_AT(contexts+3*0x1584+4)=0;
        story_loadout_frame();CHECK(loadout_ammo==16 && loadout_grants==2);
        story_loadout_reset();story_loadout_pending[0]=wire;story_loadout_pending[0].match++;
        story_loadout_frame();CHECK(loadout_ammo==16); /* stale epoch */
        story_loadout_pending[0]=wire;story_loadout_frame();
        CHECK(loadout_ammo==16 && loadout_grants==2); /* already-owned inventory preserved */
        online_mode=PC_ONLINE_ARCADE;g_esp=0x1800;WORD_AT(g_esp+4)=pool;WORD_AT(g_esp+8)=25;
        pc_story_network_loadout_grant(loadout_grant_original);
        CHECK(g_eax==11 && g_esp==0x1804 && !story_loadout_host[0].serial);
    }
    {
        /* Both authored gifts are reliable and independent; remote animation
           callbacks may not award ammunition a second time. */
        online_mode=PC_ONLINE_STORY;WORD_AT(0x76b108)=1;WORD_AT(0x76b140)=1;
        WORD_AT(0x76b1a4)=15;WORD_AT(0x79094c)=2;WORD_AT(0x7de458)=0x80008;
        ((uint8_t *)memory)[0x7de400]=2;((uint8_t *)memory)[0x7de499]=9;
        WORD_AT(0x7356d8)=0x50000;WORD_AT(0x50008)=0;WORD_AT(0x7b0c48)=0x6000;
        story_loadout_reset();g_esp=0x1800;WORD_AT(g_esp)=0x218a54;
        WORD_AT(g_esp+4)=0x50000;WORD_AT(g_esp+8)=32;WORD_AT(g_esp+12)=6;
        pc_story_network_loadout_ammo(loadout_ammo_original);
        g_esp=0x1800;WORD_AT(g_esp)=0x218a5c;pc_story_network_loadout_grant(loadout_grant_original);
        CHECK(story_loadout_host[1].weapon==32 && story_loadout_host[1].magazines==6 &&
              story_loadout_host[1].mask==2 && story_loadout_host[1].serial==2);
        const unsigned original_before=failure_original_calls;
        g_esp=0x1800;pc_story_network_handoff(frame_original);
        CHECK(g_esp==0x1804 && failure_original_calls==original_before+1); /* host original */
        WORD_AT(0x76b140)=2;g_esp=0x1800;pc_story_network_handoff(frame_original);
        CHECK(g_esp==0x1804 && failure_original_calls==original_before+1); /* guest suppressed */
        StoryLoadout rifle=story_loadout_host[1];rifle.equipped=1;StoryLoadout pistol=rifle;pistol.serial=1;pistol.weapon=25;pistol.magazines=8;
        WORD_AT(0x31000)=0;WORD_AT(0x774040)=0;
        memcpy((uint8_t *)memory+0x90000,&rifle,sizeof rifle);story_loadout_receive(0x31000,0x90000,0x1e,sizeof rifle+4);
        memcpy((uint8_t *)memory+0x90000,&pistol,sizeof pistol);story_loadout_receive(0x31000,0x90000,0x1e,sizeof pistol+4);
        const uint32_t context=0x6000+0x1584,actor=0x50000+0xea0,entity=0x76000;
        WORD_AT(context)=1;WORD_AT(context+4)=0;WORD_AT(context+0x114)=2;WORD_AT(context+0x14)=entity;
        WORD_AT(actor)=entity;WORD_AT(actor+8)=1;WORD_AT(entity+0x7c)=actor;WORD_AT(entity+0x150)=context;
        ((uint8_t *)memory)[actor+0x54c+25]=1;((uint8_t *)memory)[actor+0x54c+32]=0;
        const unsigned ammo_before=loadout_ammo,grants_before=loadout_grants;
        g_esp=0x1800;story_loadout_frame();
        CHECK(loadout_ammo==ammo_before+6 && loadout_grants==grants_before+1 &&
              ((uint8_t *)memory)[actor+0x54c+25] && ((uint8_t *)memory)[actor+0x54c+32]);
        story_loadout_frame();CHECK(loadout_ammo==ammo_before+6);
        online_mode=PC_ONLINE_ARCADE;g_esp=0x1800;pc_story_network_handoff(frame_original);
        CHECK(failure_original_calls==original_before+2 && g_esp==0x1804);
    }
    {
        online_mode=PC_ONLINE_STORY;WORD_AT(0x76b108)=1;WORD_AT(0x76b140)=2;
        WORD_AT(0x76b1a4)=15;WORD_AT(0x79094c)=2;WORD_AT(0x7de458)=0x80008;
        ((uint8_t *)memory)[0x7de400]=4;((uint8_t *)memory)[0x7de455]=10;WORD_AT(0x7356d8)=0x50000;
        const uint32_t actor=0x50000+2*0xea0;WORD_AT(actor+8)=2;
        g_esp=0x1800;WORD_AT(g_esp)=0x33acdb;WORD_AT(g_esp+4)=actor;WORD_AT(g_esp+8)=3;
        pc_story_network_team(team_original);
        CHECK(WORD_AT(actor+0x84)==1 && WORD_AT(0x1808)==3 && g_eax==77 && g_esp==0x1804);
        g_esp=0x1800;WORD_AT(g_esp)=0x25a44e;pc_story_network_team(team_original);
        CHECK(WORD_AT(actor+0x84)==1 && WORD_AT(0x1808)==3); /* every human setter preserves Story's team */
        WORD_AT(0x790950)=4;WORD_AT(0x7b0c48)=0x6000;
        for(unsigned slot=0;slot<4;slot++) {
            const uint32_t human=0x50000+slot*0xea0,context=0x6000+slot*0x1584,body=0x74000+slot*0x400;
            WORD_AT(human)=body;WORD_AT(human+8)=slot;WORD_AT(human+0x84)=slot+1;
            WORD_AT(context)=slot;WORD_AT(context+0x14)=body;
            WORD_AT(body+0x7c)=human;WORD_AT(body+0x150)=context;
        }
        for(unsigned role=1;role<=2;role++) for(unsigned phase=10;phase<=15;phase++) {
            if(phase!=10 && phase!=14 && phase!=15)continue;
            WORD_AT(0x76b140)=role;WORD_AT(0x76b1a4)=phase;
            for(unsigned slot=0;slot<4;slot++)WORD_AT(0x50000+slot*0xea0+0x84)=slot+1;
            g_esp=0x1800;story_human_teams_frame();CHECK(g_esp==0x1800);
            for(unsigned slot=0;slot<4;slot++)CHECK(WORD_AT(0x50000+slot*0xea0+0x84)==1);
        }
        g_esp=0x1800;WORD_AT(g_esp+4)=actor;
        pc_story_network_team_init(team_init_original);
        CHECK(WORD_AT(actor+0x84)==1 && g_eax==91 && g_esp==0x1804);
        WORD_AT(0x74800+0x150)=0;g_esp=0x1800;
        pc_story_network_team_init(team_init_original);CHECK(WORD_AT(actor+0x84)==1 && g_esp==0x1804);
        WORD_AT(0x74800+0x150)=0x6000+2*0x1584;
        WORD_AT(actor+0x84)=3;((uint8_t *)memory)[0x7de455]=1;
        story_human_teams_frame();CHECK(WORD_AT(actor+0x84)==3);
        ((uint8_t *)memory)[0x7de455]=10;
        WORD_AT(0x74800+0x150)=0;story_human_teams_frame();CHECK(WORD_AT(actor+0x84)==3);
        WORD_AT(0x74800+0x150)=0x6000+2*0x1584;
        g_esp=0x1800;WORD_AT(g_esp+4)=actor;WORD_AT(g_esp+8)=3;
        g_esp=0x1800;WORD_AT(g_esp)=0x33acdb;WORD_AT(actor+8)=4;
        pc_story_network_team(team_original);CHECK(WORD_AT(actor+0x84)==3); /* NPC rejected */
        WORD_AT(actor+8)=2;online_mode=PC_ONLINE_ARCADE;g_esp=0x1800;
        pc_story_network_team(team_original);CHECK(WORD_AT(actor+0x84)==3);
    }
    {
        online_mode=PC_ONLINE_STORY;WORD_AT(0x76b108)=1;WORD_AT(0x76b140)=1;
        WORD_AT(0x76b1a4)=15;WORD_AT(0x76b170)=1;WORD_AT(0x79094c)=2;WORD_AT(0x7de458)=0x80008;
        ((uint8_t *)memory)[0x7de400]=4;WORD_AT(0x7356d8)=0x50000;WORD_AT(0x7b0c48)=0x6000;
        const uint32_t actor=0x50000+4*0xea0,victim=0x78000,source=0x77000,hit=0x79000;
        WORD_AT(actor)=victim;WORD_AT(actor+8)=4;WORD_AT(victim+0x7c)=actor;
        WORD_AT(victim+0x150)=0;WORD_AT(victim+0x230)=81;
        WORD_AT(source+0x150)=0x6000;WORD_AT(0x6000)=0;WORD_AT(0x6014)=source;
        WORD_AT(hit)=victim;WORD_AT(hit+4)=source;
        const float health=10.f,amount=2.5f;
        memcpy((uint8_t *)memory+victim+0x1cc,&health,4);memcpy((uint8_t *)memory+hit+0x20,&amount,4);
        g_esp=0x1800;WORD_AT(g_esp+4)=hit;load_probe_enabled=1;
        CHECK(pc_story_network_hit_trace(hit_trace_original));
        float after;memcpy(&after,(uint8_t *)memory+victim+0x1cc,4);
        CHECK(hit_original_calls==1 && g_esp==0x1804 && g_eax==23 && after==7.5f);
        g_esp=0x1800;load_probe_enabled=0;CHECK(!pc_story_network_hit_trace(hit_trace_original));
        CHECK(hit_original_calls==1 && g_esp==0x1800);
        load_probe_enabled=1;WORD_AT(actor)=0;
        CHECK(!pc_story_network_hit_trace(hit_trace_original) && hit_original_calls==1);
        WORD_AT(actor)=victim;online_mode=PC_ONLINE_ARCADE;
        CHECK(!pc_story_network_hit_trace(hit_trace_original) && hit_original_calls==1);
        load_probe_enabled=0;
    }
#endif
#ifdef _WIN32
    {
        online_mode=PC_ONLINE_STORY;WORD_AT(0x76b108)=1;WORD_AT(0x76b140)=1;
        WORD_AT(0x76b1a4)=15;WORD_AT(0x79094c)=2;WORD_AT(0x7de458)=0x80008;
        ((uint8_t *)memory)[0x7de400]=4;WORD_AT(0x774028)=0x30000;
        story_pending_stage=1;story_reload_epoch=0;restart_calls=0;
        g_esp=0x1800;pc_story_network_pause_rows();CHECK(restart_rows==1 && g_esp==0x1800);
        WORD_AT(0x76b140)=2;pc_story_network_pause_rows();CHECK(restart_rows==1);WORD_AT(0x76b140)=1;
        const uint32_t old_match=story_npc_match();g_esp=0x1800;WORD_AT(g_esp+4)=0;
        story_npc_assembly[5][0].parts=3;story_npc_fresh[5]=1;
        pc_story_network_restart(restart_original);
        CHECK(restart_calls==1 && g_esp==0x1804 && g_eax==73 && story_reload_epoch==1 &&
              story_context_start_pending && !story_npc_assembly[5][0].parts && !story_npc_fresh[5]);
        StoryRestart message;memcpy(&message,npc_sent+4,sizeof message);
        CHECK(message.magic==STORY_RESTART_MAGIC && message.match==old_match && message.epoch==1 && !message.checkpoint);
        CHECK(story_npc_match()!=old_match);
        WORD_AT(0x76b140)=2;g_esp=0x1800;pc_story_network_restart(restart_original);
        CHECK(restart_calls==1 && g_esp==0x1804); /* guest action cannot reload */
        story_reload_epoch=0;WORD_AT(0x774040)=9;WORD_AT(0x31000)=8;
        memcpy((uint8_t *)memory+0x32000,&message,sizeof message);
        CHECK(story_restart_receive(0x31000,0x32000,0x1e,sizeof message) && restart_calls==1);
        WORD_AT(0x31000)=9;
        message.match^=1;memcpy((uint8_t *)memory+0x32000,&message,sizeof message);
        CHECK(story_restart_receive(0x31000,0x32000,0x1e,sizeof message) && restart_calls==1);
        message.match^=1;message.epoch=2;memcpy((uint8_t *)memory+0x32000,&message,sizeof message);
        CHECK(story_restart_receive(0x31000,0x32000,0x1e,sizeof message) && restart_calls==1);
        message.epoch=1;memcpy((uint8_t *)memory+0x32000,&message,sizeof message);
        CHECK(story_restart_receive(0x31000,0x32000,0x1e,sizeof message-1)==0);
        message.checkpoint=1;memcpy((uint8_t *)memory+0x32000,&message,sizeof message);
        CHECK(story_restart_receive(0x31000,0x32000,0x1e,sizeof message) && restart_calls==1);
        message.checkpoint=0;memcpy((uint8_t *)memory+0x32000,&message,sizeof message);
        g_esp=0x1800;
        CHECK(story_restart_receive(0x31000,0x32000,0x1e,sizeof message+4) && restart_calls==2 &&
              story_reload_epoch==1 && g_esp==0x1800);
        CHECK(story_restart_receive(0x31000,0x32000,0x1e,sizeof message) && restart_calls==2);
        online_mode=PC_ONLINE_ARCADE;g_esp=0x1800;pc_story_network_restart(restart_original);
        CHECK(restart_calls==3 && g_esp==0x1804 && g_eax==73);
        online_mode=PC_ONLINE_STORY;WORD_AT(0x79094c)=4;g_esp=0x1800;
        pc_story_network_restart(restart_original);CHECK(restart_calls==3 && g_esp==0x1804); /* guests cannot reload later missions either */
    }
#endif
#ifdef _WIN32
    {
        online_mode=PC_ONLINE_STORY;WORD_AT(0x76b108)=1;WORD_AT(0x76b140)=2;
        WORD_AT(0x76b1a4)=15;WORD_AT(0x79094c)=2;WORD_AT(0x7de458)=0x80008;
        ((uint8_t *)memory)[0x7de400]=4;WORD_AT(0x7356d8)=0x50000;WORD_AT(0x7b0c48)=0x6000;
        const uint32_t actor=0x50000+11*0xea0,entity=0x78000,source=0x77000,hit=0x79000;
        WORD_AT(actor)=entity;WORD_AT(actor+8)=11;WORD_AT(entity+0x7c)=actor;
        WORD_AT(entity+0x150)=0;WORD_AT(entity+0x258)=7;
        StoryNpcReplica *r=&story_npc_replicas[11];
        r->entity=entity;r->spawn=7;r->match=story_npc_match();r->pose_present=0;
        WORD_AT(source+0x150)=0x6000;WORD_AT(0x6000)=0;WORD_AT(0x6004)=0;WORD_AT(0x6014)=source;
        WORD_AT(hit)=entity;WORD_AT(hit+4)=source;WORD_AT(hit+8)=0;
        g_esp=0x1800;WORD_AT(g_esp+4)=hit;WORD_AT(0x76b170)=0;story_hit_requests=0;
        CHECK(pc_story_network_damage() && story_hit_requests==1 && g_esp==0x1800);
        WORD_AT(0x76b170)=1;CHECK(pc_story_network_damage() && story_hit_requests==1);
        WORD_AT(0x76b170)=0;WORD_AT(0x6004)=UINT32_MAX;
        CHECK(pc_story_network_damage() && story_hit_requests==1); /* remote human replay */
        WORD_AT(0x6004)=0;WORD_AT(hit+4)=0;WORD_AT(hit+8)=source;
        CHECK(pc_story_network_damage() && story_hit_requests==2); /* projectile owner */
        WORD_AT(0x6014)=0;CHECK(pc_story_network_damage() && story_hit_requests==2);
        WORD_AT(0x6014)=source;r->spawn=6;CHECK(!pc_story_network_damage());r->spawn=7;
        r->match^=1;CHECK(!pc_story_network_damage());r->match=story_npc_match();
        WORD_AT(0x76b140)=1;CHECK(!pc_story_network_damage());
        WORD_AT(0x76b140)=2;online_mode=PC_ONLINE_ARCADE;CHECK(!pc_story_network_damage());
    }
#endif
#ifdef _WIN32
    {
        online_mode=PC_ONLINE_STORY;WORD_AT(0x76b108)=1;WORD_AT(0x76b140)=1;
        WORD_AT(0x76b1a4)=15;WORD_AT(0x79094c)=2;WORD_AT(0x7de458)=0x80008;
        ((uint8_t *)memory)[0x7de400]=2;WORD_AT(0x774028)=0x30000;
        WORD_AT(0x78cec8)=2;WORD_AT(0x78cecc)=0x100000;
        uint8_t *objective=(uint8_t *)memory+0x100000;
        memset(objective,0,0x98);objective[11]=2;
        objective[0x4c+8]=2;objective[0x4c+11]=2; /* VM record must not cross the wire */
        story_objectives_reset();const unsigned sends=npc_send_calls;
        g_esp=0x1800;story_objectives_frame();CHECK(g_esp==0x1800 && npc_send_calls==sends+1);
        StoryObjective s;memcpy(&s,npc_sent+4,sizeof s);
        CHECK(s.magic==STORY_OBJECTIVE_MAGIC && s.index==0 && s.kind==0 && s.state==2);
        story_objectives_frame();CHECK(npc_send_calls==sends+1);
        WORD_AT(0x76b140)=2;WORD_AT(0x774040)=9;WORD_AT(0x31000)=8;
        memcpy((uint8_t *)memory+0x32000,&s,sizeof s);objective[11]=1;
        CHECK(story_objectives_receive(0x31000,0x32000,0x1e,sizeof s));
        story_objectives_frame();CHECK(objective[11]==1);
        WORD_AT(0x31000)=9;WORD_AT(0x7b0c48)=0x6000;
        WORD_AT(0x6004)=0;WORD_AT(0x6114)=256;WORD_AT(0x6000+0x1584+4)=UINT32_MAX;
        CHECK(story_objectives_receive(0x31000,0x32000,0x1e,sizeof s));
        const unsigned popups=objective_popups;
        story_objectives_frame();CHECK(objective[11]==2 && objective_popups==popups);
        WORD_AT(0x6114)=2;story_objectives_frame();CHECK(objective_popups==popups+1);
        story_objectives_frame();CHECK(objective_popups==popups+1);
        CHECK(story_objectives_receive(0x31000,0x32000,0x1e,sizeof s));
        story_objectives_frame();CHECK(objective_popups==popups+1);
        s.serial++;s.kind=2;memcpy((uint8_t *)memory+0x32000,&s,sizeof s);
        CHECK(story_objectives_receive(0x31000,0x32000,0x1e,sizeof s));
        CHECK(story_objectives_pending[0].kind==0); /* never replay host script callbacks */
        s.kind=0;s.match^=1;memcpy((uint8_t *)memory+0x32000,&s,sizeof s);
        CHECK(story_objectives_receive(0x31000,0x32000,0x1e,sizeof s));
        CHECK(story_objectives_pending[0].serial+1==s.serial);
        /* Player2 owns local HUD0 online. Initial host state can already match
           the loaded guest record; that still needs its first notification. */
        story_objectives_reset();WORD_AT(0x7a6198)=0;s.match=story_npc_match();s.serial=1;
        memcpy((uint8_t *)memory+0x32000,&s,sizeof s);
        WORD_AT(0x6004)=UINT32_MAX;WORD_AT(0x6000+0x1584+4)=0;WORD_AT(0x6000+0x1584+0x114)=2;
        const unsigned first_notice=objective_popups;
        CHECK(story_objectives_receive(0x31000,0x32000,0x1e,sizeof s));
        story_objectives_frame();CHECK(objective_popups==first_notice+1);
        s.serial++;memcpy((uint8_t *)memory+0x32000,&s,sizeof s);
        CHECK(story_objectives_receive(0x31000,0x32000,0x1e,sizeof s));
        story_objectives_frame();CHECK(objective_popups==first_notice+1);
        /* A checkpoint reload keeps the mission: an objective whose banner was
           already seen is not new. One that never became visible still is. */
        const float hidden=-1.f;
        story_objectives_reset();WORD_AT(0x7a6198)=0;s.serial=1;memcpy((uint8_t *)memory+0x32000,&s,sizeof s);
        CHECK(story_objectives_receive(0x31000,0x32000,0x1e,sizeof s));
        story_objectives_frame();CHECK(objective_popups==first_notice+2);
        memcpy(&WORD_AT(0x7a6198+0x144),&hidden,4);story_objectives_frame();CHECK(story_objectives_popup[0]);
        story_objectives_reload();WORD_AT(0x7a6198)=0;
        CHECK(story_objectives_receive(0x31000,0x32000,0x1e,sizeof s));
        story_objectives_frame();CHECK(objective_popups==first_notice+3);
        story_objectives_frame();CHECK(!story_objectives_popup[0]); /* visible now */
        story_objectives_reload();WORD_AT(0x7a6198)=0;
        CHECK(story_objectives_receive(0x31000,0x32000,0x1e,sizeof s));
        story_objectives_frame();story_objectives_frame();CHECK(objective_popups==first_notice+3);
        /* A retry that takes the objective back announces it again. */
        story_objectives_reload();objective[11]=1;
        CHECK(story_objectives_receive(0x31000,0x32000,0x1e,sizeof s));
        story_objectives_frame();CHECK(objective[11]==2 && objective_popups==first_notice+4);
        /* A new mission load forgets every banner. */
        story_objectives_reset();WORD_AT(0x7a6198)=0;
        CHECK(story_objectives_receive(0x31000,0x32000,0x1e,sizeof s));
        story_objectives_frame();CHECK(objective_popups==first_notice+5);
        WORD_AT(0x7a6198)=0;WORD_AT(0x7a6198+0x164)=0;WORD_AT(0x7a6198+0x144)=0;
        WORD_AT(0x78cec8)=0;WORD_AT(0x78cecc)=0;story_objectives_reset();
        WORD_AT(0x7bb1e8)=0x120000;WORD_AT(0x120004)=0x121000;
        WORD_AT(0x121000)=0x2f5520;WORD_AT(0x7bb1e0)=0x122000;
        pc_story_network_pause_style();
        float scale;memcpy(&scale,&WORD_AT(0x122050),4);CHECK(scale==1.25f);
        const float y=240.f;memcpy(&WORD_AT(0x120064),&y,4);
        WORD_AT(0x76b140)=1;pc_story_network_pause_layout(0x120000);
        float shifted;memcpy(&shifted,&WORD_AT(0x120064),4);CHECK(shifted==229.f);
        WORD_AT(0x76b140)=2;pc_story_network_pause_layout(0x120000);
        memcpy(&shifted,&WORD_AT(0x120064),4);CHECK(shifted==229.f);
        WORD_AT(0x122050)=0;WORD_AT(0x121000)=0x2cbfc0;
        pc_story_network_pause_style();CHECK(!WORD_AT(0x122050));
    }
    {
        online_mode=PC_ONLINE_STORY;WORD_AT(0x76b108)=1;WORD_AT(0x76b140)=1;
        WORD_AT(0x76b1a4)=15;WORD_AT(0x79094c)=2;WORD_AT(0x7de458)=0x80008;
        ((uint8_t *)memory)[0x7de400]=4;WORD_AT(0x790950)=4;
        WORD_AT(0x7b0c48)=0x6000;WORD_AT(0x75f5d0)=0x130000;
        memset((uint8_t *)memory+0x130000,0,4*0x238);
        for(unsigned i=0;i<4;i++) {
            const uint32_t context=0x6000+i*0x1584,entity=0x74000+i*0x400,actor=0x50000+i*0xea0;
            WORD_AT(context)=i;WORD_AT(context+0x14)=entity;
            WORD_AT(entity+0x150)=context;WORD_AT(entity+0x7c)=actor;
        }
        story_checkpoint_reset();story_reload_epoch=0;g_esp=0x1800;WORD_AT(g_esp+4)=3;
        pc_story_network_checkpoint_capture(checkpoint_capture_original);
        CHECK(g_esp==0x1804 && checkpoint_captures==1 && checkpoint_extras==2 && story_checkpoint_serial==1);
        CHECK(WORD_AT(0x130004)==8 && WORD_AT(0x130000+3*0x238+4)==8 && story_checkpoint_available(8));
        const unsigned sends=npc_send_calls;
        g_esp=0x1800;story_checkpoint_frame();CHECK(npc_send_calls==sends+1);
        StoryCheckpoint s;memcpy(&s,npc_sent+4,sizeof s);
        CHECK(s.magic==STORY_CHECKPOINT_MAGIC && s.index==3 && s.serial==1);
        story_checkpoint_frame();CHECK(npc_send_calls==sends+1);
        story_checkpoint_reset();memset((uint8_t *)memory+0x130000,0,4*0x238);
        WORD_AT(0x76b140)=2;WORD_AT(0x774040)=9;WORD_AT(0x31000)=8;
        memcpy((uint8_t *)memory+0x32000,&s,sizeof s);
        CHECK(story_checkpoint_receive(0x31000,0x32000,0x1e,sizeof s) && !story_checkpoint_pending.serial);
        WORD_AT(0x31000)=9;
        CHECK(story_checkpoint_receive(0x31000,0x32000,0x1e,sizeof s) && story_checkpoint_pending.serial==1);
        story_checkpoint_frame();
        CHECK(checkpoint_captures==2 && checkpoint_extras==4 && story_checkpoint_serial==1 && !story_checkpoint_pending.serial);
        CHECK(story_checkpoint_receive(0x31000,0x32000,0x1e,sizeof s) && !story_checkpoint_pending.serial);
        g_esp=0x1800;WORD_AT(g_esp+4)=4;pc_story_network_checkpoint_capture(checkpoint_capture_original);
        CHECK(checkpoint_captures==2 && g_esp==0x1804); /* guests cannot capture independently */
        WORD_AT(0x7b0c7c)=0x6000+3*0x1584;g_esp=0x1800;
        pc_story_network_checkpoint_restore(checkpoint_restore_original);
        CHECK(checkpoint_restores==1 && checkpoint_extra_restores==2 && g_esp==0x1804);
        CHECK(WORD_AT(0x7b0c7c)==0x6000+3*0x1584);
        WORD_AT(0x7de30c)=7;
        for(unsigned i=0;i<4;i++) {
            WORD_AT(0x6000+i*0x1584+0x114)=2;
            WORD_AT(0x130000+i*0x238+0x10)=25;
        }
        WORD_AT(0x6000+3*0x1584+0x114)=4;
        checkpoint_final_restore=1;story_checkpoint_restore_inventory();CHECK(!checkpoint_inventory_restores);
        WORD_AT(0x6000+3*0x1584+0x114)=2;
        const unsigned selections=loadout_selections;
        story_checkpoint_restore_inventory();CHECK(checkpoint_inventory_restores==4 && loadout_selections==selections+4);
        CHECK(!story_checkpoint_restore_pending);
        story_checkpoint_restore_inventory();CHECK(checkpoint_inventory_restores==4);
        checkpoint_final_restore=0;
        WORD_AT(0x76b140)=1;g_esp=0x1800;WORD_AT(g_esp+4)=8;
        const unsigned reloads=restart_calls;pc_story_network_restart(restart_original);
        CHECK(restart_calls==reloads+1 && story_checkpoint_serial==1 && story_reload_epoch==1);
        StoryRestart restart;memcpy(&restart,npc_sent+4,sizeof restart);CHECK(restart.checkpoint==8);
        WORD_AT(0x76b140)=2;story_reload_epoch=0;
        memcpy((uint8_t *)memory+0x32000,&restart,sizeof restart);
        CHECK(story_restart_receive(0x31000,0x32000,0x1e,sizeof restart));
        CHECK(restart_calls==reloads+2 && story_checkpoint_serial==1 && story_reload_epoch==1);
        WORD_AT(0x130004)=0;g_esp=0x1800;
        pc_story_network_checkpoint_restore(frame_original);
        CHECK(checkpoint_extra_restores==2 && g_esp==0x1804); /* fresh loads do not restore blank extras */
        story_checkpoint_reset();
    }
    {
        /* The host's checkpoint world reaches the guest intact, handles stay
           local, and a reload waits for it instead of being ignored. */
        online_mode=PC_ONLINE_STORY;WORD_AT(0x76b108)=1;WORD_AT(0x76b1a4)=15;WORD_AT(0x79094c)=4;
        WORD_AT(0x7de458)=0x80008;((uint8_t *)memory)[0x7de400]=2;WORD_AT(0x790950)=2;
        WORD_AT(0x774028)=0x30000;WORD_AT(0x774040)=9;WORD_AT(0x31000)=9;WORD_AT(0x7b0c48)=0x6000;
        WORD_AT(0x75f5d0)=0x130000;memset((uint8_t *)memory+0x130000,0,4*0x238);
        for(unsigned i=0;i<2;i++) {
            const uint32_t context=0x6000+i*0x1584,entity=0x74000+i*0x400,actor=0x50000+i*0xea0;
            WORD_AT(context)=i;WORD_AT(context+0x14)=entity;WORD_AT(entity+0x150)=context;WORD_AT(entity+0x7c)=actor;
        }
        memset((uint8_t *)memory+0x140000,0,0x4000);
        WORD_AT(0x140010)=2;WORD_AT(0x140088)=0;WORD_AT(0x140018)=1;
        WORD_AT(0x75cca8)=40;WORD_AT(0x75cca4)=0x141000;WORD_AT(0x75ccb8)=0;WORD_AT(0x75c144)=0x142000;
        WORD_AT(0x75c140)=0x142800;WORD_AT(0x75c150)=120;WORD_AT(0x6f2ed8)=0x143000;WORD_AT(0x6f1e1c)=0;WORD_AT(0x6f32e0)=0x143800;
        for(uint32_t i=0;i<160;i++) WORD_AT(0x141000+i*4)=1000+i;
        WORD_AT(0x143000)=0xaaaa;WORD_AT(0x143004)=7;WORD_AT(0x143014)=0xbbbb;WORD_AT(0x143018)=8;
        WORD_AT(0x76b140)=1;story_reload_epoch=0;story_rejoin_pending=0;story_checkpoint_reset();story_snapshot_clear();
        WORD_AT(0x7de318)+=1000;g_esp=0x1800;WORD_AT(g_esp+4)=5;
        pc_story_network_checkpoint_capture(checkpoint_capture_original);
        CHECK(story_snapshot_unpack(story_snapshots[0].data,story_snapshots[0].bytes,story_snapshot_raw)==4+640+45*8+120+40+4);
        CHECK(story_checkpoint_host.bytes==story_snapshots[0].bytes && story_checkpoint_host.bytes<800 && story_checkpoint_host.mask==32);
        CHECK(!story_snapshot_unpack(story_snapshots[0].data,story_snapshots[0].bytes-1u,story_snapshot_raw));
        g_esp=0x1800;story_checkpoint_frame();StoryCheckpoint head;memcpy(&head,npc_sent+4,sizeof head);
        CHECK(head.magic==STORY_CHECKPOINT_MAGIC);
        StorySnapshotPart parts[8];unsigned part_count=0;
        for(uint32_t before;;) {
            before=story_snapshots[0].cursor;if(before>=story_snapshots[0].bytes) break;
            const uint32_t end=story_snapshots[0].bytes;story_snapshots[0].bytes=end;
            StorySnapshotPart p={STORY_SNAPSHOT_PART_MAGIC,story_npc_base_match(),0,story_snapshots[0].id,before,0,{0}};
            p.length=end-before<STORY_SNAPSHOT_PART?end-before:STORY_SNAPSHOT_PART;
            memcpy(p.bytes,story_snapshots[0].data+before,p.length);CHECK(part_count<8);parts[part_count++]=p;
            story_snapshots[0].cursor+=STORY_SNAPSHOT_PART;
        }
        CHECK(part_count>=3);story_snapshots[0].cursor=0;
        const unsigned part_sends=npc_send_calls;story_snapshot_flush();CHECK(npc_send_calls==part_sends+part_count);
        CHECK(!memcmp(npc_sent+4,&parts[part_count-1],sizeof parts[0]));
        story_snapshot_frame();CHECK(npc_send_calls==part_sends+part_count);

        /* Guest: different world, two missed reload generations. */
        WORD_AT(0x76b140)=2;story_checkpoint_reset();story_snapshot_clear();memset((uint8_t *)memory+0x130000,0,4*0x238);
        for(uint32_t i=0;i<160;i++) WORD_AT(0x141000+i*4)=0;
        WORD_AT(0x143000)=0xcccc;WORD_AT(0x143004)=0;WORD_AT(0x143014)=0xdddd;WORD_AT(0x143018)=0;
        head.epoch=3;head.match=story_npc_match_at(3);
        memcpy((uint8_t *)memory+0x32000,&head,sizeof head);const unsigned loads=restart_calls;
        CHECK(story_checkpoint_receive(0x31000,0x32000,0x1e,sizeof head) && story_restart_pending_epoch==3);
        g_esp=0x1800;story_checkpoint_frame();story_restart_frame();
        CHECK(restart_calls==loads && !story_reload_epoch); /* captured locally, host world still missing */
        for(unsigned i=0;i<part_count;i++) if(i!=2) {
            memcpy((uint8_t *)memory+0x32000,&parts[i],sizeof parts[i]);
            CHECK(story_snapshot_receive(0x31000,0x32000,0x1e,sizeof parts[i]));
        }
        WORD_AT(0x7de318)+=90;const unsigned asks=npc_send_calls;story_snapshot_frame();CHECK(npc_send_calls==asks+1);
        StorySnapshotHead ask;memcpy(&ask,npc_sent+4,sizeof ask);CHECK(ask.magic==STORY_SNAPSHOT_ASK_MAGIC && ask.id==head.snapshot);
        story_checkpoint_frame();story_restart_frame();CHECK(restart_calls==loads);
        memcpy((uint8_t *)memory+0x32000,&parts[2],sizeof parts[2]);
        CHECK(story_snapshot_receive(0x31000,0x32000,0x1e,sizeof parts[2]) && story_snapshots[0].complete);
        story_checkpoint_frame();CHECK(story_checkpoint_available(32));
        for(uint32_t i=0;i<160;i++) CHECK(WORD_AT(0x141000+i*4)==1000+i);
        CHECK(WORD_AT(0x143000)==0xcccc && WORD_AT(0x143004)==7 && WORD_AT(0x143014)==0xdddd && WORD_AT(0x143018)==8);
        story_restart_frame();CHECK(restart_calls==loads+1 && story_reload_epoch==3 && story_checkpoint_available(32));
        story_restart_frame();CHECK(restart_calls==loads+1);

        /* A joining guest takes the running mission and keeps its bookmark. */
        WORD_AT(0x76b140)=1;WORD_AT(0x78cd54)=0x55;const unsigned saves=world_saves;
        story_snapshot_live(77);CHECK(world_saves==saves+3 && WORD_AT(0x141000)==1000);
        story_snapshot_live(77);CHECK(world_saves==saves+3);
        StorySnapshotHead live;memcpy(&live,npc_sent+4,sizeof live);
        WORD_AT(0x76b140)=2;WORD_AT(0x78cd54)=0;story_snapshots[1].id=0;story_snapshot_live_wanted=1;
        memcpy((uint8_t *)memory+0x32000,&live,sizeof live);
        CHECK(story_snapshot_receive(0x31000,0x32000,0x1e,sizeof live) && story_snapshots[1].id==live.id);
        story_snapshots[1].complete=1;WORD_AT(0x7de30c)=7;story_context_start_pending=0;
        const unsigned restores=world_restores;story_snapshot_join_frame();
        CHECK(world_restores==restores+3 && WORD_AT(0x78cd54)==0x55 && WORD_AT(0x141000)==1000);
        story_snapshot_join_frame();CHECK(world_restores==restores+3);

        /* One decision per section change: the partner's stale position must
           not switch back or move the leading player. */
        for(unsigned i=0;i<2;i++) {WORD_AT(0x6000+i*0x1584+0x1568)=1;WORD_AT(0x50000+i*0xea0+0x678)=3;}
        WORD_AT(0x76b140)=1;WORD_AT(0x7de314)=1;WORD_AT(0x6000+4)=0;WORD_AT(0x7584+4)=UINT32_MAX;
        story_section_reset();section_loads=section_moves=0;
        g_esp=0x1800;pc_story_network_section(section_original_call);CHECK(g_esp==0x1804 && !section_loads && !section_original);
        WORD_AT(0x6000+0x1568)=2;
        for(unsigned i=0;i<60;i++) {++WORD_AT(0x7de318);g_esp=0x1800;pc_story_network_section(section_original_call);}
        CHECK(section_loads==1 && !section_moves && WORD_AT(0x7de314)==2);
        StorySection section=story_section_state;CHECK(section.section==2 && section.move_mask==2 && section.node==321);
        WORD_AT(0x7584+0x1568)=2;g_esp=0x1800;pc_story_network_section(section_original_call);CHECK(!story_section_wait[1]);
        WORD_AT(0x7584+0x1568)=1;g_esp=0x1800;pc_story_network_section(section_original_call);
        CHECK(section_loads==2 && section_moves==1 && section_moved_slot==0); /* guest walks back: host follows once */
        /* Guest applies the host's section and moves only its own player. */
        WORD_AT(0x76b140)=2;WORD_AT(0x7de314)=1;WORD_AT(0x6000+4)=UINT32_MAX;WORD_AT(0x7584+4)=0;
        story_section_reset();section_loads=section_moves=0;
        WORD_AT(0x6000+0x1568)=2;WORD_AT(0x7584+0x1568)=1;
        g_esp=0x1800;pc_story_network_section(section_original_call);CHECK(!section_loads); /* never its own decision */
        section.match=story_npc_match();memcpy((uint8_t *)memory+0x32000,&section,sizeof section);
        CHECK(story_section_receive(0x31000,0x32000,0x1e,sizeof section));
        WORD_AT(0x7de458)|=0x200;g_esp=0x1800;pc_story_network_section(section_original_call);CHECK(!section_loads);
        WORD_AT(0x7de458)&=~0x200u;
        for(unsigned i=0;i<3;i++) {g_esp=0x1800;pc_story_network_section(section_original_call);}
        CHECK(section_loads==1 && section_moves==1 && section_moved_slot==1);
        online_mode=PC_ONLINE_ARCADE;g_esp=0x1800;pc_story_network_section(section_original_call);CHECK(section_original==1);

        /* A cutscene section refused while another one loaded is asked for again;
           every other request during a cutscene stays refused. */
        online_mode=PC_ONLINE_STORY;WORD_AT(0x7de458)=0x80208;WORD_AT(0x7de314)=1;WORD_AT(0x78cd58)=UINT32_MAX;
        for(unsigned i=0;i<5;i++) {
            WORD_AT(0x6d7840)=i==0?8:0x10;WORD_AT(0x1800)=i==1?0x237c07:0x238105;WORD_AT(0x1804)=i==4?3:2;
            WORD_AT(0x78cd58)=i==2?16:UINT32_MAX;g_esp=0x1800;
            if(i==4) online_mode=PC_ONLINE_ARCADE;
            pc_story_network_section_load(section_request_call);
            CHECK(g_esp==0x1804 && WORD_AT(0x7de458)==0x80208);
            CHECK(section_requests==i+1 && section_refused==(i<3?i+1:i) && WORD_AT(0x7de314)==(i<3?1:2));
        }

        /* A script seats both players on the host: the guest gets the order for
           its own player once, and only an exact vehicle with a free seat. */
        {
            const uint32_t pool=WORD_AT(0x72f5e8),count=WORD_AT(0x7b4fac),tank=0x210000,body=WORD_AT(0x7584+0x14),token=WORD_AT(body+0x2c);
            memset((uint8_t *)memory+tank,0,2*0x2e8);memset((uint8_t *)memory+0x211000,0,0x200);
            WORD_AT(0x72f5e8)=tank;WORD_AT(0x7b4fac)=2;WORD_AT(tank+0x20)=0x400000;WORD_AT(tank+0x60)=0x54414e4b;
            WORD_AT(tank+0x94)=77;WORD_AT(tank+0x7c)=0x211000;WORD_AT(0x211140)=2;WORD_AT(body+0x2c)=0x1234;
            online_mode=PC_ONLINE_STORY;WORD_AT(0x7de458)=0x80008;WORD_AT(0x76b140)=1;WORD_AT(0x7584+4)=UINT32_MAX;WORD_AT(0x7de318)=1000;
            story_board_reset();
            WORD_AT(0x1804)=tank;WORD_AT(0x1808)=WORD_AT(0x6000+0x14);WORD_AT(0x180c)=0;WORD_AT(0x6000+4)=0;
            g_esp=0x1800;pc_story_network_board(board_original_call);CHECK(!story_board_state[1].serial); /* own player */
            WORD_AT(0x1808)=body;WORD_AT(0x180c)=1;g_esp=0x1800;pc_story_network_board(board_original_call);
            const StoryBoard order=story_board_state[1];
            CHECK(g_esp==0x1804 && order.serial==1 && order.slot==1 && order.seat==1 && order.index==0 && order.tag==0x54414e4b && order.model==77);
            WORD_AT(0x76b140)=2;WORD_AT(0x7584+4)=0;WORD_AT(0x7584+0x114)=0x100;story_board_reset();
            memcpy((uint8_t *)memory+0x32000,&order,sizeof order);CHECK(story_board_receive(0x31000,0x32000,0x1e,sizeof order));
            story_board_frame();CHECK(!board_calls); /* still held by the cutscene */
            WORD_AT(0x7584+0x114)=2;WORD_AT(0x2110a4)=0x9999;story_board_frame();CHECK(!board_calls); /* seat taken */
            WORD_AT(0x2110a4)=0x1234;WORD_AT(tank+0x94)=78;story_board_frame();CHECK(!board_calls); /* another vehicle */
            WORD_AT(tank+0x94)=77;story_board_frame();CHECK(board_calls==1 && WORD_AT(0x7584+0x114)==0x400);
            CHECK(story_board_receive(0x31000,0x32000,0x1e,sizeof order));
            WORD_AT(0x7584+0x114)=2;story_board_frame();CHECK(board_calls==1); /* leaving stays possible */
            story_board_reset();CHECK(story_board_receive(0x31000,0x32000,0x1e,sizeof order));
            WORD_AT(0x7de318)+=601;story_board_frame();CHECK(board_calls==1);
            WORD_AT(0x72f5e8)=pool;WORD_AT(0x7b4fac)=count;WORD_AT(body+0x2c)=token;story_board_reset();
        }

        /* CB110 closes slot1's camera, the guest's only picture, in cutscenes. */
        online_mode=PC_ONLINE_STORY;WORD_AT(0x7584+8)=0x146000;WORD_AT(0x7b0cc0)=0x146000;
        WORD_AT(0x146218)=0;WORD_AT(0x14621c)=4;WORD_AT(0x7de458)=0x80208;story_cine_state.serial=5;
        story_cine_cutscene_view();CHECK(WORD_AT(0x14621c)==4); /* still loading */
        WORD_AT(0x146218)=0x1b;WORD_AT(0x76b140)=1;story_cine_cutscene_view();CHECK(WORD_AT(0x14621c)==4);
        WORD_AT(0x76b140)=2;story_cine_cutscene_view();CHECK(WORD_AT(0x14621c)==5 && !story_cine_state.serial);
        WORD_AT(0x7de458)=0x80008;WORD_AT(0x14621c)=4;story_cine_cutscene_view();CHECK(WORD_AT(0x14621c)==4);
        WORD_AT(0x7584+8)=0;WORD_AT(0x7b0cc0)=0;
        /* Host-run scripts reach a guest whose own trigger never fired. */
        online_mode=PC_ONLINE_STORY;WORD_AT(0x78cd90)=0x144000;WORD_AT(0x78cd8c)=0x145000;WORD_AT(0x78cdcc)=2;
        memset((uint8_t *)memory+0x144000,0,0x2000);
        for(uint32_t i=0;i<40;i++) WORD_AT(0x144000+i*0x48)=0x145800;
        WORD_AT(0x145000)=0x144000+3*0x48;WORD_AT(0x145004)=0x144000+4*0x48;WORD_AT(0x145808)=0x26;
        StoryScripts scripts={STORY_SCRIPTS_MAGIC,story_npc_match(),40,{0}};scripts.bits[0]=(1u<<3)|(1u<<9);
        story_scripts_reset();story_snapshot_live_wanted=0;
        for(unsigned i=0;i<4;i++) {
            CHECK(!WORD_AT(0x144000+3*0x48+0x2c));
            memcpy((uint8_t *)memory+0x32000,&scripts,sizeof scripts);
            CHECK(story_scripts_receive(0x31000,0x32000,0x1e,sizeof scripts));
            WORD_AT(0x7de318)+=30;story_scripts_frame();
        }
        CHECK(WORD_AT(0x144000+3*0x48+0x2c)==1 && !WORD_AT(0x144000+4*0x48+0x2c) && !WORD_AT(0x144000+9*0x48+0x2c));
        story_scripts_reset();story_checkpoint_reset();story_snapshot_clear();story_section_reset();story_reload_epoch=0;
        WORD_AT(0x75cca8)=0;WORD_AT(0x78cd90)=0;WORD_AT(0x79094c)=2;story_restart_pending_epoch=0;
    }
    {
        online_mode=PC_ONLINE_STORY;WORD_AT(0x76b108)=1;WORD_AT(0x76b140)=1;
        WORD_AT(0x76b1a4)=15;WORD_AT(0x79094c)=2;WORD_AT(0x7de458)=0x80008;
        ((uint8_t *)memory)[0x7de400]=2;WORD_AT(0x774028)=0x30000;
        story_effect_reset();g_esp=0x1800;
        const float point=12.f,normal=1.f;
        memcpy(&WORD_AT(0x170000),&point,4);memcpy(&WORD_AT(0x170010),&normal,4);
        pc_story_network_effect_decision(effect_decision_original,0);
        CHECK(effect_decisions==1 && g_esp==0x1804 && g_eax==99);
        StoryEffect s;memcpy(&s,npc_sent+4,sizeof s);
        CHECK(story_effect_valid(&s) && s.kind==0 && s.position[0]==12.f && s.color==0x7f123456);
        WORD_AT(0x76b140)=2;WORD_AT(0x774040)=9;WORD_AT(0x31000)=8;
        memcpy((uint8_t *)memory+0x32000,&s,sizeof s);
        CHECK(story_effect_receive(0x31000,0x32000,0x1e,sizeof s) && !story_effect_count);
        WORD_AT(0x31000)=9;
        CHECK(story_effect_receive(0x31000,0x32000,0x1e,sizeof s) && story_effect_count==1);
        CHECK(story_effect_receive(0x31000,0x32000,0x1e,sizeof s) && story_effect_count==1);
        WORD_AT(0x7de30c)=7;g_esp=0x1800;WORD_AT(0x150098)=0;
        story_effect_frame();CHECK(effect_emitters==1 && WORD_AT(0x150098)==0x7f123456 && g_esp==0x1800);
        story_effect_frame();CHECK(effect_emitters==1);
        g_esp=0x1800;pc_story_network_effect_decision(effect_decision_original,0);
        CHECK(effect_decisions==1 && g_esp==0x1804); /* no guest RNG/effect decision */
        s.serial++;s.kind=2;s.a=2;s.b=0;s.options=0;
        memcpy((uint8_t *)memory+0x32000,&s,sizeof s);
        CHECK(story_effect_receive(0x31000,0x32000,0x1e,sizeof s));story_effect_frame();
        CHECK(effect_trails==1 && effect_moves==1 && story_effect_trail==0x160000);
        s.serial++;s.a=3;memcpy((uint8_t *)memory+0x32000,&s,sizeof s);
        CHECK(story_effect_receive(0x31000,0x32000,0x1e,sizeof s));story_effect_frame();
        CHECK(effect_trails==1 && effect_moves==2);
        s.serial++;s.a=0;memcpy((uint8_t *)memory+0x32000,&s,sizeof s);
        CHECK(story_effect_receive(0x31000,0x32000,0x1e,sizeof s));story_effect_frame();
        CHECK(effect_deletes==1 && !story_effect_trail);
        s.serial++;s.kind=1;s.a=39;s.b=UINT32_MAX;s.options=1;s.value=0.f;
        memcpy((uint8_t *)memory+0x32000,&s,sizeof s);
        CHECK(story_effect_receive(0x31000,0x32000,0x1e,sizeof s));story_effect_frame();CHECK(effect_blasts==1);
        s.serial++;s.position[0]=NAN;memcpy((uint8_t *)memory+0x32000,&s,sizeof s);
        CHECK(story_effect_receive(0x31000,0x32000,0x1e,sizeof s) && !story_effect_count);
        s.position[0]=12.f;s.match^=1;memcpy((uint8_t *)memory+0x32000,&s,sizeof s);
        CHECK(story_effect_receive(0x31000,0x32000,0x1e,sizeof s) && !story_effect_count);
        s.match^=1;s.serial=8;s.kind=2;s.a=0;s.b=0;s.options=0;s.value=0.f;
        memcpy((uint8_t *)memory+0x32000,&s,sizeof s);
        CHECK(story_effect_receive(0x31000,0x32000,0x1e,sizeof s));story_effect_frame();
        s.serial=7;s.kind=1;s.a=39;s.b=UINT32_MAX;s.options=1;
        memcpy((uint8_t *)memory+0x32000,&s,sizeof s);
        CHECK(story_effect_receive(0x31000,0x32000,0x1e,sizeof s));story_effect_frame();CHECK(effect_blasts==2);
        CHECK(story_effect_receive(0x31000,0x32000,0x1e,sizeof s));story_effect_frame();CHECK(effect_blasts==2);
        /* A near guest feels the same bomb even when slot0 is far away.
           Serial rejection also prevents repeated feedback on retransmission. */
        {
            const uint32_t pool=0x6000,local=pool+0x1584,camera=0x190000;
            WORD_AT(0x7b0c48)=pool;WORD_AT(pool)=0;WORD_AT(pool+4)=2;WORD_AT(pool+8)=0;
            WORD_AT(local)=1;WORD_AT(local+4)=0;WORD_AT(local+8)=camera;
            float eye[3]={22.f,0.f,0.f};memcpy((uint8_t *)memory+camera+0x27c,eye,sizeof eye);
            memset(s.position,0,sizeof s.position);s.position[0]=12.f;
            s.serial=20;
            memcpy((uint8_t *)memory+0x32000,&s,sizeof s);
            CHECK(story_effect_valid(&s));story_effect_receive(0x31000,0x32000,0x1e,sizeof s);story_effect_frame();
            CHECK(bomb_shakes==1 && WORD_AT(local+0xfbc)==0x40300000u && WORD_AT(local+0xfc0)==0x3f666666u);
            story_effect_receive(0x31000,0x32000,0x1e,sizeof s);story_effect_frame();CHECK(bomb_shakes==1);
            eye[0]=100.f;memcpy((uint8_t *)memory+camera+0x27c,eye,sizeof eye);
            s.serial++;memcpy((uint8_t *)memory+0x32000,&s,sizeof s);
            story_effect_receive(0x31000,0x32000,0x1e,sizeof s);story_effect_frame();CHECK(bomb_shakes==1);
        }
        /* Captured physical barrel path, outside the ambience decision scope.
           Both owner arguments are nonzero local entities; time is arg7. */
        story_effect_reset();WORD_AT(0x76b140)=1;g_esp=0x1800;
        WORD_AT(g_esp)=0xbc70c;WORD_AT(g_esp+4)=1;WORD_AT(g_esp+8)=23;
        WORD_AT(g_esp+12)=0x170000;WORD_AT(g_esp+16)=0;
        WORD_AT(g_esp+20)=0x72000;WORD_AT(g_esp+24)=0x73000;
        WORD_AT(g_esp+28)=0;WORD_AT(g_esp+32)=1;
        const unsigned sends=npc_send_calls;
        pc_story_network_effect_create(effect_factory_original,1);
        CHECK(npc_send_calls==sends+1 && g_esp==0x1804);
        memcpy(&s,npc_sent+4,sizeof s);CHECK(s.kind==4 && s.a==1 && s.b==23 && s.value==0 && s.position[0]==12.f);
        WORD_AT(0x76b140)=2;memcpy((uint8_t *)memory+0x32000,&s,sizeof s);
        CHECK(story_effect_receive(0x31000,0x32000,0x1e,sizeof s));story_effect_frame();
        CHECK(effect_barrels==1 && !story_effect_barrel_replay && !story_effect_cosmetic_depth);
        CHECK(story_effect_receive(0x31000,0x32000,0x1e,sizeof s));story_effect_frame();CHECK(effect_barrels==1);
        s.serial++;s.a=2;CHECK(!story_effect_valid(&s));s.a=1;s.value=1;CHECK(!story_effect_valid(&s));
        /* Actual recorded mesh1341 callback218650 produces authored47,
           using the guest weapon class and a non-null hit direction. */
        story_effect_reset();WORD_AT(0x76b140)=1;g_esp=0x1800;
        WORD_AT(g_esp)=0x218702;WORD_AT(g_esp+4)=47;WORD_AT(g_esp+8)=35;
        WORD_AT(g_esp+12)=0x170000;WORD_AT(g_esp+16)=0x170010;
        WORD_AT(g_esp+20)=0x72000;WORD_AT(g_esp+24)=0;
        WORD_AT(g_esp+28)=0;WORD_AT(g_esp+32)=1;
        pc_story_network_effect_create(effect_factory_original,1);
        memcpy(&s,npc_sent+4,sizeof s);CHECK(s.kind==4 && s.a==47 && s.b==23 && s.decal_flags==1 && s.direction[0]==1.f);
        WORD_AT(0x76b140)=2;memcpy((uint8_t *)memory+0x32000,&s,sizeof s);
        CHECK(story_effect_receive(0x31000,0x32000,0x1e,sizeof s));story_effect_frame();CHECK(effect_barrels==2);
        s.serial++;s.a=40;memcpy((uint8_t *)memory+0x32000,&s,sizeof s);
        CHECK(story_effect_receive(0x31000,0x32000,0x1e,sizeof s));story_effect_frame();
        CHECK(effect_barrels==3); /* preserve the paired authored profile */
        s.decal_flags=2;CHECK(!story_effect_valid(&s));s.decal_flags=1;
        s.a=41;CHECK(!story_effect_valid(&s));s.a=40;
        s.direction[0]=NAN;CHECK(!story_effect_valid(&s));

        /* The recorded barricade callback2160D0 emits two profile18 blasts,
           independent of host random ambience. Both replay once cosmetically. */
        story_effect_reset();WORD_AT(0x76b140)=1;g_esp=0x1800;
        for(unsigned blast=0;blast<2;blast++) {
            WORD_AT(g_esp)=blast?0x21617a:0x216135;WORD_AT(g_esp+4)=18;WORD_AT(g_esp+8)=UINT32_MAX;
            WORD_AT(g_esp+12)=0x170000;WORD_AT(g_esp+16)=0x170010;
            WORD_AT(g_esp+20)=WORD_AT(g_esp+24)=WORD_AT(g_esp+28)=0;WORD_AT(g_esp+32)=1;
            pc_story_network_effect_create(effect_factory_original,1);
            memcpy(&s,npc_sent+4,sizeof s);
            CHECK(s.kind==4 && s.a==18 && s.serial==blast+1 && s.decal_flags==1 && story_effect_valid(&s));
            WORD_AT(0x76b140)=2;memcpy((uint8_t *)memory+0x32000,&s,sizeof s);
            const unsigned before=effect_barrels;
            story_effect_receive(0x31000,0x32000,0x1e,sizeof s);story_effect_frame();
            CHECK(effect_barrels==before+1 && !story_effect_barrel_replay && !story_effect_cosmetic_depth);
            story_effect_receive(0x31000,0x32000,0x1e,sizeof s);story_effect_frame();CHECK(effect_barrels==before+1);
            WORD_AT(0x76b140)=1;g_esp=0x1800;
        }
        s.a=19;CHECK(!story_effect_valid(&s));

        story_effect_reset();
    }
    {
        online_mode=PC_ONLINE_STORY;WORD_AT(0x76b108)=1;WORD_AT(0x76b140)=2;
        WORD_AT(0x76b1a4)=15;WORD_AT(0x79094c)=2;WORD_AT(0x7de458)=0x80008;
        ((uint8_t *)memory)[0x7de400]=2;WORD_AT(0x790950)=2;WORD_AT(0x7de30c)=7;
        WORD_AT(0x7b0c48)=0x6000;WORD_AT(0x7b0c7c)=0x6000;
        const uint32_t own=0x6000+0x1584;
        WORD_AT(0x6000)=0;WORD_AT(0x6004)=0;WORD_AT(0x6008)=0;WORD_AT(0x6014)=0x74000;
        WORD_AT(own)=1;WORD_AT(own+4)=0;WORD_AT(own+8)=0x1b0000;WORD_AT(own+0x14)=0x74400;
        WORD_AT(0x74000+0x150)=0x6000;WORD_AT(0x74400+0x150)=own;
        WORD_AT(0x733100)=0x180000;WORD_AT(0x733104)=1;WORD_AT(0x1800bc)=0x4352434d;
        WORD_AT(0x70e164)=0x190000;WORD_AT(0x190020)=1;WORD_AT(0x1b021c)=0x112;
        WORD_AT(0x774040)=9;WORD_AT(0x31000)=9;story_cine_reset();
        StoryCinematic s;memset(&s,0,sizeof s);
        s.magic=STORY_CINE_MAGIC;s.match=story_npc_match();s.serial=1;s.active=1;s.opening=1;
        s.view_visible=1;s.pose_present=1;s.pose.clip=42;s.pose.next_clip=43;
        s.cue_serial=1;s.cue_active=1;s.cue_tag=0x4352434d;s.cue_flags=4;s.cue_mode=11;
        s.fade_present=1;s.fade[0]=0x3f000000;s.fade[2]=0x3f800000;s.fade[4]=0x3e800000;
        CHECK(story_cine_valid(&s,1));
        StoryCinematicBase base;memcpy(base.state,&s,STORY_CINE_BASE_BYTES);base.checksum=story_cine_checksum(&s);
        StoryCinematicPose pose={STORY_CINE_POSE_MAGIC,s.match,s.serial,base.checksum,s.pose};
        memcpy((uint8_t *)memory+0x32000,&base,sizeof base);memcpy((uint8_t *)memory+0x33000,&pose,sizeof pose);
        WORD_AT(0x31000)=8;
        CHECK(story_cine_receive(0x31000,0x32000,0x1e,sizeof base) && !story_cine_parts);
        WORD_AT(0x31000)=9;
        CHECK(story_cine_receive(0x31000,0x33000,0x1e,sizeof pose) && !story_cine_seen);
        CHECK(story_cine_receive(0x31000,0x32000,0x1e,sizeof base) && story_cine_seen==1);
        g_esp=0x1800;g_eax=123;story_cine_frame();
        CHECK(cine_begins==1 && WORD_AT(0x1b021c)==0x113 && !WORD_AT(0x190020) && WORD_AT(0x190008)==s.fade[0]);
        CHECK(g_esp==0x1800 && g_eax==123 && WORD_AT(0x7b0c48)==0x6000 && WORD_AT(0x790950)==2 && WORD_AT(0x7b0c7c)==0x6000);
        story_cine_frame();CHECK(cine_begins==1);
        /* Original Scotland25C525/25C555 resets P2's state and view after the
           host cue begins. The same serial must recover that displaced view. */
        WORD_AT(own+0x114)=2;WORD_AT(0x1b0218)=0;WORD_AT(0x1b026c)=0x4dcb10;
        story_cine_frame();CHECK(cine_begins==2 && WORD_AT(own+0x114)==256);
        CHECK(WORD_AT(0x1b0218)==17 && WORD_AT(0x1b026c)==0x180000);
        story_cine_frame();CHECK(cine_begins==2); /* Never restart an intact camera. */
        CHECK(pc_story_network_cinematic_pose(0x74400) && npc_last_pose.clip==42);
        WORD_AT(0x76b140)=1;CHECK(!pc_story_network_cinematic_pose(0x74000));
        CHECK(pc_story_network_cinematic_pose(0x74400));WORD_AT(0x76b140)=0;
        CHECK(!pc_story_network_cinematic_pose(0x74400));WORD_AT(0x76b140)=2;
        s.view_visible=0;s.serial=2;s.cue_serial=2;s.cue_active=0;s.cue_tag=0;s.active=0;s.opening=0;s.pose_present=0;
        memset(&s.pose,0,sizeof s.pose);memcpy(base.state,&s,STORY_CINE_BASE_BYTES);base.checksum=story_cine_checksum(&s);
        memcpy((uint8_t *)memory+0x32000,&base,sizeof base);WORD_AT(own+0x1580)=0xdeadbeef;
        CHECK(story_cine_receive(0x31000,0x32000,0x1e,sizeof base));story_cine_frame();
        CHECK(cine_ends==1 && WORD_AT(0x1b021c)==0x112 && WORD_AT(own+0x114)==2 && !pc_story_network_cinematic_pose(0x74400));
        story_cine_frame();CHECK(cine_ends==1);
        WORD_AT(own+0x114)=256; /* Late local script state after explicit host end. */
        story_cine_frame();CHECK(WORD_AT(own+0x114)==2 && cine_ends==1);
        s.serial=3;s.match^=1;memcpy(base.state,&s,STORY_CINE_BASE_BYTES);base.checksum=story_cine_checksum(&s);
        memcpy((uint8_t *)memory+0x32000,&base,sizeof base);
        CHECK(story_cine_receive(0x31000,0x32000,0x1e,sizeof base) && story_cine_seen==2);
        s.match^=1;s.fade[0]=0x7fc00000;CHECK(!story_cine_valid(&s,1));
        s.fade[0]=0;s.serial=4;s.feed_serial=1;s.feed_active=1;s.feed_tag=0x4352434d;s.feed_remaining=5.f;
        WORD_AT(0x733108)=0x200000;story_cine_state=s;
        story_cine_frame();story_cine_frame();CHECK(feed_starts==1 && !feed_stops);
        story_cine_state.feed_serial=2;story_cine_state.feed_active=0;
        story_cine_frame();CHECK(feed_stops==1);
        /* Scripted camera track outside a cutscene (mission6 boss). */
        WORD_AT(0x7e3954)=0x7000;WORD_AT(0x701c)=0x7100;WORD_AT(0x7e03c0+0x254*2)=7;WORD_AT(0x1b0218)=0;
        {
            const float later=2.f;const uint32_t view=0x1b0000;StoryCinematic h={0};
            WORD_AT(view+0x21c)=0x80804433;WORD_AT(view+0xfd0)=0x254;WORD_AT(view+0xfd4)=0;
            memset(&story_cine_state,0,sizeof story_cine_state);
            story_cine_shot_publish(&h,view);CHECK(!h.shot_active && !h.shot_serial); /* ordinary view */
            WORD_AT(view+0x218)=0x1b;WORD_AT(0x7de458)=0x80208;
            story_cine_shot_publish(&h,view);CHECK(!h.shot_active); /* cutscene plays on every peer */
            WORD_AT(0x7de458)=0x80008;story_cine_shot_publish(&h,view);
            CHECK(h.shot_active && h.shot_serial==1 && h.shot==0x254 && h.shot_flags==0x00800000u);
            story_cine_state=h;memcpy(&WORD_AT(view+0xfd4),&later,4);
            story_cine_shot_publish(&h,view);CHECK(h.shot_serial==1);
            WORD_AT(view+0xfd4)=0;story_cine_state=h;story_cine_shot_publish(&h,view);CHECK(h.shot_serial==2); /* restarted */
            h.magic=STORY_CINE_MAGIC;h.serial=1;CHECK(story_cine_valid(&h,1));
            h.shot_flags|=1;CHECK(!story_cine_valid(&h,1));h.shot_flags&=~1u;
            WORD_AT(view+0x218)=0;story_cine_state=h;story_cine_state.match=story_npc_match();story_cine_state.view_visible=1;
            story_cine_frame();CHECK(shot_begins==1 && WORD_AT(view+0x218)==0x1b && WORD_AT(view+0xfd0)==0x254);
            CHECK(WORD_AT(0x7b0c48)==0x6000 && WORD_AT(0x790950)==2 && WORD_AT(0x7b0c7c)==0x6000);
            WORD_AT(view+0x218)=0;story_cine_frame();CHECK(shot_begins==1); /* a track the guest finished stays finished */
            WORD_AT(view+0x218)=0x1b;story_cine_state.shot_active=0;story_cine_frame();
            CHECK(shot_ends==1 && !WORD_AT(view+0x218));
            WORD_AT(view+0x218)=0x1b;story_cine_frame();CHECK(shot_ends==1); /* never closes another camera */
            WORD_AT(view+0x218)=0;story_cine_state.shot_active=1;story_cine_state.shot=9;WORD_AT(0x7e03c0+9*2)=0xffff;
            story_cine_frame();CHECK(shot_begins==1); /* unknown track */
            memset(&story_cine_state,0,sizeof story_cine_state);
        }
        /* Boss, escort and object bars belong to one entity of the host view. */
        {
            const uint32_t pool=0x210000,boss=pool+0x2e8,actors=0x220000,ally=0x230000,host_view=0x6000;
            const float hundred=100.f,forty=40.f;StoryCinematic h={0};
            const uint32_t old_pool=WORD_AT(0x72f5e8),old_count=WORD_AT(0x7b4fac),old_actors=WORD_AT(0x7356d8);
            memset((uint8_t *)memory+pool,0,2*0x2e8);memset((uint8_t *)memory+ally,0,0x2e8);memset((uint8_t *)memory+actors,0,4*0xea0);
            WORD_AT(0x72f5e8)=pool;WORD_AT(0x7b4fac)=2;WORD_AT(0x7356d8)=actors;story_world_reset();
            WORD_AT(boss+0x20)=1;WORD_AT(boss+0x94)=0x281;WORD_AT(boss+0x60)=0x50524e43;
            memcpy(&WORD_AT(boss+0x1cc),&forty,4);memcpy(&WORD_AT(boss+0x1d8),&hundred,4);
            WORD_AT(host_view+0xff4)=0;story_cine_meter_publish(&h,host_view);CHECK(!h.meter_actor && !h.meter_key);
            WORD_AT(host_view+0xff4)=boss;story_cine_meter_publish(&h,host_view);
            CHECK(h.meter_key && !h.meter_actor && h.meter_model==0x281 && h.meter_health==40.f && h.meter_max==100.f);
            h.magic=STORY_CINE_MAGIC;h.serial=1;CHECK(story_cine_valid(&h,1));
            h.meter_max=0.f;CHECK(!story_cine_valid(&h,1));h.meter_max=100.f;
            WORD_AT(boss+0x1cc)=0;WORD_AT(own+0xff4)=0;
            story_cine_meter_apply(&h,own);
            CHECK(WORD_AT(own+0xff4)==boss && !memcmp(&WORD_AT(boss+0x1cc),&forty,4));
            StoryCinematic none={0};story_cine_meter_apply(&none,own);CHECK(!WORD_AT(own+0xff4));
            WORD_AT(own+0xff4)=0x12345;story_cine_meter_apply(&none,own);CHECK(WORD_AT(own+0xff4)==0x12345); /* the guest's own choice */
            WORD_AT(ally+0x20)=8;WORD_AT(ally+0x7c)=actors+2*0xea0;WORD_AT(ally+0x94)=0x330;WORD_AT(actors+2*0xea0)=ally;
            memcpy(&WORD_AT(ally+0x1cc),&forty,4);memcpy(&WORD_AT(ally+0x1d8),&hundred,4);
            memset(&h,0,sizeof h);WORD_AT(host_view+0xff4)=ally;story_cine_meter_publish(&h,host_view);
            CHECK(h.meter_actor==3 && !h.meter_key);WORD_AT(own+0xff4)=0;story_cine_meter_apply(&h,own);CHECK(WORD_AT(own+0xff4)==ally);
            /* The ally's name tag travels, and is lent only while its bar is drawn. */
            WORD_AT(ally+0x94)=0x596;WORD_AT(0x1c0028)=0x50415250;WORD_AT(WORD_AT(ally+0x7c)+0xbf0)=0x1c0000;
            memset(&h,0,sizeof h);WORD_AT(host_view+0xff4)=ally;story_cine_meter_publish(&h,host_view);
            CHECK(h.meter_model==0x596 && h.meter_state==0x50415250);
            meter_actor=WORD_AT(ally+0x7c);WORD_AT(meter_actor+0xbf0)=0;story_cine_meter_apply(&h,own);
            {const uint32_t draw_view=WORD_AT(0x7b0c7c),draw_role=WORD_AT(0x76b140);
             WORD_AT(0x7b0c7c)=own;WORD_AT(0x76b140)=2;g_esp=0x1800;
             pc_story_network_meter_draw(meter_draw_original);
             CHECK(meter_draw_tag==0x50415250 && !WORD_AT(meter_actor+0xbf0) && g_esp==0x1804);
             WORD_AT(meter_actor+0xbf0)=0x1c0000;WORD_AT(0x1c0028)=7;g_esp=0x1800;
             pc_story_network_meter_draw(meter_draw_original);CHECK(meter_draw_tag==7 && WORD_AT(meter_actor+0xbf0)==0x1c0000);
             WORD_AT(meter_actor+0xbf0)=0;WORD_AT(0x1c0028)=0;WORD_AT(0x7b0c7c)=draw_view;WORD_AT(0x76b140)=draw_role;}
            WORD_AT(ally+0x28)=0x80000000;story_cine_meter_apply(&h,own);CHECK(!WORD_AT(own+0xff4)); /* removed character */
            WORD_AT(ally+0x28)=0;WORD_AT(ally+0x20)=0x20000;memset(&h,0,sizeof h);story_cine_meter_publish(&h,host_view);
            CHECK(!h.meter_actor && !h.meter_key); /* aimed vehicle is personal */
            WORD_AT(host_view+0xff4)=WORD_AT(own+0xff4)=0;story_cine_meter_entity=story_cine_meter_key=0;
            WORD_AT(0x72f5e8)=old_pool;WORD_AT(0x7b4fac)=old_count;WORD_AT(0x7356d8)=old_actors;story_world_reset();
        }
        /* The mission clock runs on the host; the guest only shows it. */
        {
            const uint32_t clock=0x7a6160+0x173c,view=WORD_AT(own+4),old[4]={WORD_AT(clock),WORD_AT(clock+4),WORD_AT(clock+8),WORD_AT(clock+12)};
            const float left=119.5f,local=60.f;StoryCinematic h={0};
            WORD_AT(own+4)=0;WORD_AT(clock)=0;story_cine_countdown_publish(&h,own);CHECK(h.countdown==0.f);
            memcpy(&WORD_AT(clock),&left,4);story_cine_countdown_publish(&h,own);CHECK(h.countdown==119.5f);
            h.magic=STORY_CINE_MAGIC;h.serial=1;CHECK(story_cine_valid(&h,1));
            h.countdown=-1.f;CHECK(!story_cine_valid(&h,1));h.countdown=119.5f;
            WORD_AT(clock)=WORD_AT(clock+4)=WORD_AT(clock+12)=0;WORD_AT(clock+8)=0x373510;
            story_cine_countdown_apply(&h,own);
            CHECK(!memcmp(&WORD_AT(clock),&left,4) && WORD_AT(clock+4)==119 && !WORD_AT(clock+8) && WORD_AT(clock+12)==0x373540);
            h.countdown=0.f;memcpy(&WORD_AT(clock),&local,4);WORD_AT(clock+8)=0x373510;
            story_cine_countdown_apply(&h,own);CHECK(!WORD_AT(clock) && !WORD_AT(clock+8) && !WORD_AT(clock+12)); /* never fails the mission alone */
            WORD_AT(own+4)=UINT32_MAX;story_cine_countdown_publish(&h,own);CHECK(h.countdown==0.f); /* no own screen */
            WORD_AT(own+4)=view;for(unsigned i=0;i<4;i++)WORD_AT(clock+i*4)=old[i];
        }
        story_cine_reset();
        /* A late join's first host snapshot can already be inactive. It has
           never observed an active->inactive edge but still owns an intro view. */
        memset(&story_cine_state,0,sizeof story_cine_state);
        story_cine_state.serial=1;story_cine_state.match=story_npc_match();
        story_cine_state.view_visible=1;story_rejoin_view_pending=1;
        WORD_AT(own+0x114)=2;const unsigned ends_before_join=cine_ends;
        story_cine_state.active=1;g_esp=0x1800;story_cine_frame();
        CHECK(cine_ends==ends_before_join && story_rejoin_view_pending); /* Host still in a cinematic. */
        story_cine_state.active=0;g_esp=0x1800;story_cine_frame();
        CHECK(cine_ends==ends_before_join+1 && !story_rejoin_view_pending && g_esp==0x1800);
        CHECK(WORD_AT(0x7b0c48)==0x6000 && WORD_AT(0x790950)==2 && WORD_AT(0x7b0c7c)==0x6000);
        story_cine_frame();CHECK(cine_ends==ends_before_join+1);
        story_cine_reset();
        story_cine_state.serial=1;story_cine_state.match=story_npc_match();
        story_cine_state.control_lock=1;story_cine_state.view_visible=1;
        WORD_AT(own+0x114)=2;WORD_AT(own+0xa8)=0xc2a61000;
        g_esp=0x1800;const unsigned before_leadin=cine_ends;story_cine_frame();
        CHECK(WORD_AT(own+0x114)==256 && story_cine_control_held==own);
        CHECK(WORD_AT(own+0xa8)==0xc2a61000 && cine_ends==before_leadin && g_esp==0x1800);
        story_cine_frame();CHECK(WORD_AT(own+0x114)==256 && cine_ends==before_leadin);
        story_cine_state.control_lock=0;story_cine_frame();
        CHECK(WORD_AT(own+0x114)==2 && !story_cine_control_held && cine_ends==before_leadin);
        story_cine_state.control_lock=2;CHECK(!story_cine_valid(&story_cine_state,0));
        story_cine_reset();
        story_lobby_mission=0; /* This preparation guard is authored by mission one. */
        StoryCinematic guarded={0};WORD_AT(0x600c)=0x8080;
        story_cine_control_prepare(&guarded,0x6000);CHECK(guarded.control_lock);
        guarded.active=1;story_cine_control_prepare(&guarded,0x6000);CHECK(guarded.control_lock);
        guarded.active=0;story_cine_control_prepare(&guarded,0x6000);CHECK(!guarded.control_lock);
        WORD_AT(0x600c)=0x80;story_cine_control_prepare(&guarded,0x6000);
        WORD_AT(0x600c)=0x8080;story_cine_control_prepare(&guarded,0x6000);CHECK(guarded.control_lock);
        guarded.opening=1;story_cine_control_prepare(&guarded,0x6000);CHECK(!guarded.control_lock);
        story_cine_reset();WORD_AT(0x600c)=0x80;
        WORD_AT(0x76b140)=1;WORD_AT(0x6008)=0x1b0000;
        g_esp=0x1800;WORD_AT(g_esp+4)=own;WORD_AT(g_esp+8)=0x180000;
        WORD_AT(g_esp+16)=4;WORD_AT(g_esp+20)=11;
        CHECK(story_cine_script(script_original,0xd4b00));
        CHECK(story_cine_cue_serial==1 && story_cine_cue_active && story_cine_anchor==own);
        g_esp=0x1800;WORD_AT(g_esp+4)=0x6000;
        CHECK(story_cine_script(script_original,0xd4b00));
        CHECK(story_cine_cue_serial==1 && story_cine_anchor==own); /* Same scene, two roles. */
        g_esp=0x1800;WORD_AT(g_esp+4)=own;
        CHECK(story_cine_script(reset_original,0xd4be0));
        CHECK(story_cine_cue_serial==2 && !story_cine_cue_active);
        /* An explicit camera end wins over stale global/human freeze bits. */
        WORD_AT(0x6114)=256;WORD_AT(0x7de45c)=0x02000000;
        CHECK(!story_cine_host_active(0,0x6000) && story_cine_host_active(1,0x6000));
        story_cine_cue_active=1;CHECK(story_cine_host_active(0,0x6000));
        story_cine_reset();CHECK(story_cine_host_active(0,0x6000));
        /* Closing SCAM prevents a later unrelated guard pulse from freezing
           guests again. A genuine new camera begin remains authoritative. */
        WORD_AT(0x1800bc)=0x5343414d;
        g_esp=0x1800;WORD_AT(g_esp+4)=0x6000;
        CHECK(story_cine_script(script_original,0xd4b00));
        g_esp=0x1800;CHECK(story_cine_script(reset_original,0xd4be0));
        CHECK(story_cine_sniper_complete);
        guarded.active=0;guarded.opening=0;WORD_AT(0x600c)=0x80;
        story_cine_control_prepare(&guarded,0x6000);
        WORD_AT(0x600c)=0x8080;story_cine_control_prepare(&guarded,0x6000);CHECK(!guarded.control_lock);
        guarded.active=1;story_cine_control_prepare(&guarded,0x6000);CHECK(guarded.control_lock);
        WORD_AT(0x1800bc)=0x4352434d;WORD_AT(0x600c)=0x80;WORD_AT(0x6114)=2;WORD_AT(0x7de45c)=0;
        story_cine_reset();
    }
    {
        online_mode=PC_ONLINE_STORY;WORD_AT(0x76b108)=1;WORD_AT(0x76b140)=1;
        story_lobby_mission=0;story_pending_stage=1;WORD_AT(0x79094c)=2;
        WORD_AT(0x7de458)=0x80008;WORD_AT(0x7de30c)=7;WORD_AT(0x7de400)=(WORD_AT(0x7de400)&~255u)|2u;
        story_checkpoint_serial=0;story_loadout_reset();WORD_AT(0x7b0c48)=0x6000;
        WORD_AT(0x7407c)=0x50000;WORD_AT(0x50000)=0x74000;
        WORD_AT(0x5018c)=0x1d0000;WORD_AT(0x1d007c)=0x500a4;WORD_AT(0x50190)=0x50000;
        for(unsigned i=0;i<2;i++) {
            const uint32_t context=0x6000+i*0x1584,entity=0x74000+i*0x400;
            WORD_AT(context+0x14)=entity;WORD_AT(entity+0x150)=context;WORD_AT(entity+4)=0x1c0000+i*0x100;
        }
        g_esp=0x1800;pc_story_network_world_visibility(visibility_original);
        CHECK(g_esp==0x1804 && !WORD_AT(0x74010) && WORD_AT(0x1c0010)==0x170000 && !WORD_AT(0x74410));
        CHECK(!WORD_AT(0x1d0010) && !WORD_AT(0x1d000c));
        CHECK(WORD_AT(0x7b4cc0)==0x1e0000 && WORD_AT(0x7b54d8)==1);
        story_loadout_host[0].equipped=1;story_loadout_host[0].match=story_npc_match();g_esp=0x1800;
        WORD_AT(0x6000+0x14f8)=3;pc_story_network_world_visibility(visibility_original);
        CHECK(WORD_AT(0x74410)==0x5678ffff && WORD_AT(0x7b54d8)==4);
        /* Mode3 can persist after the handoff. It must not replay a frozen
           opening pose over live remote player animations until the next cue. */
        WORD_AT(0x6008)=0x1b0000;WORD_AT(0x6114)=2;WORD_AT(0x7de45c)=0;
        WORD_AT(0x774028)=0x30000;story_cine_published=0;story_cine_cue_active=0;
        g_esp=0x1800;story_cine_frame();
        CHECK(!story_cine_state.opening && !story_cine_state.active);
        CHECK(!pc_story_network_cinematic_pose(0x74400));
        WORD_AT(0x6008)=0;
        WORD_AT(0x6000+0x14f8)=0;g_esp=0x1800;
        pc_story_network_world_visibility(visibility_original);
        CHECK(WORD_AT(0x74010)==0x1234ffff && WORD_AT(0x1c0010)==0x170000 && WORD_AT(0x74410)==0x5678ffff);
        CHECK(WORD_AT(0x1d0010)==0x1234ffff);
        CHECK(WORD_AT(0x7b4cc0)==0x74000 && WORD_AT(0x7b54d8)==4);
        WORD_AT(0x76b140)=2;g_esp=0x1800;pc_story_network_world_visibility(visibility_original);
        CHECK(!WORD_AT(0x74010) && WORD_AT(0x1c0010)==0x170000);story_checkpoint_serial=1;
        g_esp=0x1800;pc_story_network_world_visibility(visibility_original);CHECK(WORD_AT(0x74010)==0x1234ffff && WORD_AT(0x1c0010)==0x170000);
        WORD_AT(0x76b140)=1;
        WORD_AT(0x7de458)=0x880008;WORD_AT(0x7de45c)=0x8000;
        g_esp=0x1800;WORD_AT(g_esp)=0x69518;
        pc_story_network_stage_builder(stage_original);
        CHECK(g_esp==0x1804 && g_eax==77 && WORD_AT(0x79094c)==2 && WORD_AT(0x7de458)==0x880008);
        story_pending_stage=2;WORD_AT(0x79094c)=25;WORD_AT(0x7de458)=0x20000000;
        g_esp=0x1800;WORD_AT(g_esp)=0x65ccf;pc_story_network_stage_builder(stage_original);
        CHECK(g_esp==0x1804 && WORD_AT(0x79094c)==25 && WORD_AT(0x78ad50)==2);
        WORD_AT(0x76b140)=2;story_pending_stage=3;g_esp=0x1800;
        const unsigned calls=failure_original_calls;pc_story_network_advance(frame_original);
        CHECK(g_esp==0x1804 && failure_original_calls==calls);
        g_esp=0x1800;pc_story_network_result_action(frame_original,0u);
        CHECK(g_esp==0x1804 && failure_original_calls==calls); /* guest menu stays open */
        story_pending_stage=1;WORD_AT(0x76b140)=1;WORD_AT(0x79094c)=2;
        WORD_AT(0x7de458)=0x80008;WORD_AT(0x6000)=0;WORD_AT(0x6004)=0;
        WORD_AT(0x7b0c7c)=0x7584;WORD_AT(0x7ba9e0)=1;
        g_esp=0x1800;pc_story_network_result_menu(result_menu_original);
        CHECK(g_eax==77 && g_esp==0x1804 && WORD_AT(0x7b0c7c)==0x7584 && WORD_AT(0x7ba9e0)==1);
        const unsigned restarts=restart_calls;
        g_esp=0x1800;pc_story_network_result_action(frame_original,1u);
        CHECK(g_esp==0x1804 && restart_calls==restarts+1 && failure_original_calls==calls);
        WORD_AT(0x76b140)=2;g_esp=0x1800;pc_story_network_result_action(frame_original,1u);
        CHECK(g_esp==0x1804 && restart_calls==restarts+1 && failure_original_calls==calls);
        g_esp=0x1800;WORD_AT(g_esp+20)=0x2eb0c0;CHECK(story_result_button(frame_original) && g_esp==0x1804);
        g_esp=0x1800;WORD_AT(g_esp+20)=0x2eb290;CHECK(story_result_button(frame_original));
        g_esp=0x1800;WORD_AT(g_esp+20)=0x2eaf60;CHECK(!story_result_button(frame_original) && g_esp==0x1800);
        {
            story_cine_reset();WORD_AT(0x7de400)=4;WORD_AT(0x790950)=4;WORD_AT(0x7b0c48)=0x6000;
            WORD_AT(0x76b140)=1;
            for(unsigned slot=0;slot<4;slot++) {
                const uint32_t context=0x6000+slot*0x1584,body=0x74000+slot*0x400;
                WORD_AT(context)=slot;WORD_AT(context+4)=slot?4:0;WORD_AT(context+0x14)=body;WORD_AT(context+0x114)=2;
                WORD_AT(body+0x150)=context;WORD_AT(body+0x7c)=0x90000+slot*0xea0;
            }
            const float feet[3]={-81.33f,-12.38f,-127.84f};memcpy((uint8_t *)memory+0x60a8,feet,12);
            StoryCinematic rally={0};rally.active=1;rally.magic=STORY_CINE_MAGIC;rally.serial=1;
            story_cine_rally_prepare(&rally);CHECK(rally.rally_mask==14 && rally.rally_serial==1);
            story_cine_rally_apply(&rally);CHECK(rally_moves==2);
            CHECK(WORD_AT(0x74064)==0 && WORD_AT(0x74464)==0); /* authored roles unchanged */
            float x;memcpy(&x,(uint8_t *)memory+0x74864,4);CHECK(fabsf(x-(-82.58f))<.0001f);
            story_cine_rally_apply(&rally);CHECK(rally_moves==2); /* duplicate state never teleports twice */
            memset(story_cine_rally_applied,0,sizeof story_cine_rally_applied);WORD_AT(0x76b140)=2;
            WORD_AT(0x6000+2*0x1584+4)=0;story_cine_rally_apply(&rally);CHECK(rally_moves==3);
            CHECK(story_cine_rally_applied[2]==1 && !story_cine_rally_applied[3]);
            /* The second original role must stage and freeze immediately too,
               even when no primary-context camera cue was published. */
            WORD_AT(0x6000+2*0x1584+4)=4;WORD_AT(0x7584+4)=0;
            story_cine_rally_apply(&rally);CHECK(rally_moves==4 && WORD_AT(0x7698)==256);
            WORD_AT(0x74464)=0;WORD_AT(0x90000+0xea0+0xc04)=0x123400;
            story_cine_rally_apply(&rally);CHECK(rally_moves==5 && !WORD_AT(0x90000+0xea0+0xc04));
            memcpy(&x,(uint8_t *)memory+0x74464,4);CHECK(fabsf(x-(-81.33f))<.0001f);
            WORD_AT(0x7584+4)=4;WORD_AT(0x6000+2*0x1584+4)=0;
            story_cine_state=rally;story_cine_state.active=1;
            WORD_AT(0x60a8)=0xc2b00000; /* first sample was before authored warp */
            StoryCinematic moved={0};moved.active=1;story_cine_rally_prepare(&moved);
            CHECK(moved.rally_serial==2 && moved.rally[0][0]==-88.f);
            story_cine_state=moved;StoryCinematic stable={0};stable.active=1;
            story_cine_rally_prepare(&stable);CHECK(stable.rally_serial==2);
            memcpy((uint8_t *)memory+0x60a8,feet,12);story_cine_state=rally;
            StoryCinematic end={0};end.active=0;story_cine_rally_prepare(&end);
            CHECK(end.rally_serial==1 && end.rally_mask==14);
            story_rejoin_view_pending=1;story_cine_rally_apply(&end);
            CHECK(rally_moves==5 && story_cine_rally_applied[2]==1);story_rejoin_view_pending=0;
            WORD_AT(0x7584+4)=0;WORD_AT(0x6000+2*0x1584+4)=4;WORD_AT(0x7584+8)=0x1b0000;
            end.serial=2;end.match=story_npc_match();end.view_visible=1;
            story_cine_state=end;story_cine_was_active=1;
            const unsigned released=cine_ends;g_esp=0x1800;story_cine_frame();
            CHECK(rally_moves==5 && cine_ends==released+1 && WORD_AT(0x7698)==2);
            WORD_AT(0x74464)=0x41200000;story_cine_frame();
            CHECK(rally_moves==5 && cine_ends==released+1 && WORD_AT(0x74464)==0x41200000);
            story_cine_state.rally_serial=100;story_cine_frame();
            CHECK(rally_moves==5 && WORD_AT(0x74464)==0x41200000 && WORD_AT(0x7698)==2);
            end.opening=1;end.rally_serial=0;story_cine_rally_prepare(&end);CHECK(end.rally_serial==100);
            rally.rally_mask=1;CHECK(!story_cine_valid(&rally,0));rally.rally_mask=14;
            rally.rally[2][0]=NAN;CHECK(!story_cine_valid(&rally,0));
            /* Replicated owned positions return to the host. A guest anchor
               must not advance itself by the guest staging offset each tick. */
            for(unsigned slot=1;slot<4;slot++) {
                const uint32_t anchor=0x6000+slot*0x1584;
                story_cine_anchor=anchor;memcpy((uint8_t *)memory+anchor+0xa8,feet,12);
                memset(&story_cine_state,0,sizeof story_cine_state);
                for(unsigned tick=0;tick<60;tick++) {
                    StoryCinematic next={0};next.active=1;story_cine_rally_prepare(&next);
                    CHECK(!memcmp(next.rally[slot-1],feet,12));
                    memcpy((uint8_t *)memory+anchor+0xa8,next.rally[slot-1],12);
                    story_cine_state=next;CHECK(next.rally_serial==1);
                }
            }
            story_cine_reset();WORD_AT(0x7de400)=2;WORD_AT(0x790950)=2;
        }
        /* Blood uses local texture resolution and the original decal API,
           including mode4 ground pools; no health routine is replayed. */
        story_effect_reset();WORD_AT(0x7de30c)=7;WORD_AT(0x774040)=0;WORD_AT(0x31000)=0;
        StoryEffect blood={0};blood.magic=STORY_EFFECT_MAGIC;blood.match=story_npc_match();blood.serial=1;
        blood.kind=3;blood.a=957;blood.b=1;blood.color=0x7f1e1e32;blood.options=4;
        blood.value=1.f;blood.decal_flags=1;blood.room=3;blood.position[0]=1.f;blood.direction[1]=-1.f;
        memcpy((uint8_t *)memory+0x32000,&blood,sizeof blood);
        CHECK(story_effect_receive(0x31000,0x32000,0x1e,sizeof blood));
        CHECK(story_effect_receive(0x31000,0x32000,0x1e,sizeof blood));
        g_esp=0x1800;story_effect_frame();CHECK(blood_decals==1 && g_esp==0x1800);
        WORD_AT(0x4d2d64+957*24)=777;g_esp=0x1800;
        WORD_AT(g_esp+4)=777;WORD_AT(g_esp+8)=1;WORD_AT(g_esp+12)=blood.color;WORD_AT(g_esp+16)=4;
        WORD_AT(g_esp+20)=0x3f800000;WORD_AT(g_esp+24)=1;WORD_AT(g_esp+28)=3;
        WORD_AT(g_esp+32)=0x33000;WORD_AT(g_esp+36)=0x33010;
        memcpy((uint8_t *)memory+0x33000,blood.position,12);memcpy((uint8_t *)memory+0x33010,blood.direction,12);
        pc_story_network_blood_decal(blood_original);CHECK(g_eax==1 && g_esp==0x1804 && story_local_blood_count==1);
        blood.serial=2;memcpy((uint8_t *)memory+0x32000,&blood,sizeof blood);
        story_effect_receive(0x31000,0x32000,0x1e,sizeof blood);story_effect_frame();CHECK(blood_decals==1);
        WORD_AT(0x7de318)+=31;CHECK(!story_effect_blood_seen_locally(&blood));
        blood.value=-1.f;CHECK(!story_effect_valid(&blood));
        blood.value=1.f;blood.a=964;CHECK(!story_effect_valid(&blood));
        /* Frontend and movie payloads never dereference retired human bodies;
           the shared guard also protects ordinary Online transitions. */
        online_mode=PC_ONLINE_ARCADE;WORD_AT(0x79094c)=101;g_esp=0x1800;
        pc_network_player_payload(frame_original);CHECK(failure_original_calls==calls && g_esp==0x1804);
        WORD_AT(0x79094c)=2;WORD_AT(0x790950)=2;WORD_AT(0x7b0c48)=0;
        g_esp=0x1800;pc_network_player_payload(frame_original);CHECK(failure_original_calls==calls);
        WORD_AT(0x76b108)=0;g_esp=0x1800;pc_network_player_payload(frame_original);
        CHECK(failure_original_calls==calls+1 && g_esp==0x1804);
    }
#endif
#ifdef _WIN32
    {
        online_mode=PC_ONLINE_STORY;WORD_AT(0x76b108)=1;WORD_AT(0x76b140)=1;WORD_AT(0x76b1a4)=15;
        WORD_AT(0x79094c)=2;WORD_AT(0x7de458)=0x80008;WORD_AT(0x7de30c)=7;
        WORD_AT(0x7de400)=2;((uint8_t *)memory)[0x7de455]=10;
        WORD_AT(0x72f5e8)=0x210000;WORD_AT(0x7b4fac)=2;story_world_reset();
        const uint32_t a=0x210000,b=a+0x2e8;
        memset((uint8_t *)memory+a,0,2*0x2e8);WORD_AT(a+0x20)=1;WORD_AT(a+0x2c)=11;
        WORD_AT(a+0x60)=0x42415252;WORD_AT(a+0x94)=20;WORD_AT(a+0x230)=101;
        const uint32_t key=pc_story_network_world_key(a);CHECK(key && pc_story_network_world_entity(key)==a);
        /* Local first-person models are not persistent world props. A fresh
           unnamed model can otherwise hash identically on host and guest. */
        memcpy((uint8_t *)memory+b,(uint8_t *)memory+a,0x2e8);
        WORD_AT(b+0x2c)=22;WORD_AT(b+0x28)=0x40000000;WORD_AT(b+0x34)=0xca;
        CHECK(!pc_story_network_world_key(b) && pc_story_network_world_entity(key)==a);
        for(unsigned room=0xcau;room<=0xceu;room++) {
            WORD_AT(b+0x34)=room;CHECK(!pc_story_network_world_key(b));
        }
        /* Even a previously cached prop key cannot admit a recycled FP model. */
        WORD_AT(b+0x28)=0;WORD_AT(b+0x34)=0;CHECK(pc_story_network_world_key(b)==key);
        WORD_AT(b+0x28)=0x40000000;WORD_AT(b+0x34)=0xca;
        CHECK(!pc_story_network_world_key(b));
        /* Unnamed machine guns share a model: only their place tells them
           apart, while their runtime IDs differ between the two peers. */
        {
            uint8_t before_a[0x2e8],before_b[0x2e8];
            memcpy(before_a,(void *)((uintptr_t)a+g_xbox_mem_offset),0x2e8u);
            memcpy(before_b,(void *)((uintptr_t)b+g_xbox_mem_offset),0x2e8u);
            memset((void *)((uintptr_t)a+g_xbox_mem_offset),0,0x2e8u);
            memset((void *)((uintptr_t)b+g_xbox_mem_offset),0,0x2e8u);
            const float near_gun=-65.35f,far_gun=48.1f;
            WORD_AT(a+0x20)=WORD_AT(b+0x20)=0x200u;WORD_AT(a+0x94)=WORD_AT(b+0x94)=14u;
            WORD_AT(a+0x60)=WORD_AT(b+0x60)=UINT32_MAX;
            WORD_AT(a+0x2c)=0x55000180u;WORD_AT(b+0x2c)=0x55c00182u;
            WORD_AT(a+0x230)=0x1c9u;
            memcpy((void *)((uintptr_t)(a+0x64u)+g_xbox_mem_offset),&near_gun,4u);
            memcpy((void *)((uintptr_t)(b+0x64u)+g_xbox_mem_offset),&far_gun,4u);
            const uint32_t near_key=pc_story_network_world_key(a),far_key=pc_story_network_world_key(b);
            CHECK(near_key && far_key && near_key!=far_key);
            CHECK(pc_story_network_world_entity(near_key)==a && pc_story_network_world_entity(far_key)==b);
            WORD_AT(a+0x230)=0x1ccu;WORD_AT(a+0x2c)=0x53800182u;
            CHECK(pc_story_network_world_key(a)==near_key);
            memcpy((void *)((uintptr_t)a+g_xbox_mem_offset),before_a,0x2e8u);
            memcpy((void *)((uintptr_t)b+g_xbox_mem_offset),before_b,0x2e8u);
        }
        WORD_AT(a+0x28)=0x80000000;CHECK(!pc_story_network_world_entity(key));
        WORD_AT(a+0x28)=0;
        const unsigned before_fp_sends=npc_send_calls;
        g_esp=0x1800;WORD_AT(g_esp+4)=b;pc_story_network_world_remove(world_remove_original);
        CHECK(npc_send_calls==before_fp_sends && (WORD_AT(b+0x28)&0x80000000u));
        memset((uint8_t *)memory+b,0,0x2e8);

        g_esp=0x1800;WORD_AT(g_esp+4)=a;pc_story_network_world_remove(world_remove_original);
        StoryWorldRemove removal;memcpy(&removal,npc_sent+4,sizeof removal);
        CHECK(g_eax==37 && g_esp==0x1804 && removal.key==key && removal.magic==STORY_WORLD_REMOVE_MAGIC);
        /* The other peer constructs this prop in another pool slot and has
           another original network ID. Authored identity still resolves it. */
        memcpy((uint8_t *)memory+b,(uint8_t *)memory+a,0x2e8);
        WORD_AT(a+0x28)=0x80000000;WORD_AT(b+0x28)=0;WORD_AT(b+0x2c)=44;WORD_AT(b+0x230)=555;
        CHECK(pc_story_network_world_entity(key)==b);
        WORD_AT(0x76b140)=2;WORD_AT(0x774040)=0;WORD_AT(0x31000)=1;
        memcpy((uint8_t *)memory+0x32000,&removal,sizeof removal);
        story_world_receive(0x31000,0x32000,0x1e,sizeof removal);CHECK(!story_world_count);
        WORD_AT(0x31000)=0;story_world_receive(0x31000,0x32000,0x1e,sizeof removal);
        story_world_receive(0x31000,0x32000,0x1e,sizeof removal);CHECK(story_world_count==1);
        story_world_frame();CHECK(world_removed==1 && !pc_story_network_world_entity(key));
        /* Replay the exact recorded tag47525452 -> tag47525442 mesh replacement. */
        WORD_AT(a+0x28)=0;WORD_AT(a+0x94)=1344;WORD_AT(a+0x60)=0x47525452;
        WORD_AT(a+0x64)=0x3f800000;WORD_AT(a+0xc0)=0x40000000;
        WORD_AT(b+0x28)=0x80000000;WORD_AT(b+0x60)=0;
        WORD_AT(0x78b860+1345*2)=0;WORD_AT(0x791d4c)=0x250000;
        WORD_AT(0x250000)=1;WORD_AT(0x25002c)=0;
        removal.serial++;removal.key=pc_story_network_world_key(a);
        memcpy((uint8_t *)memory+0x32000,&removal,sizeof removal);
        story_world_receive(0x31000,0x32000,0x1e,sizeof removal);g_esp=0x1800;story_world_frame();
        CHECK(barricade_meshes==1 && WORD_AT(b+0x60)==0x47525442 && (WORD_AT(a+0x28)&0x80000000));
        story_world_receive(0x31000,0x32000,0x1e,sizeof removal);story_world_frame();CHECK(barricade_meshes==1);
        WORD_AT(a+0x28)=0;story_world_barricade(a);CHECK(barricade_meshes==1); /* existing replacement */
        WORD_AT(b+0x28)=0x80000000;WORD_AT(0x25002c)=0x12345;
        story_world_barricade(a);CHECK(barricade_meshes==1); /* never replay a script initializer */
        WORD_AT(0x25002c)=0;WORD_AT(a+0x60)=0x42415252;
        story_world_barricade(a);CHECK(barricade_meshes==1); /* unrelated prop */

        /* Mission2's tank: the host's state, place and health win; a guest
           never damages it and reports only its own hit on the open hatch. */
        {
            static uint8_t kept[2*0x2e8];memcpy(kept,(uint8_t *)memory+a,sizeof kept);
            const uint32_t scene=WORD_AT(0x79094c),contexts=WORD_AT(0x7b0c48),actors=WORD_AT(0x7356d8),node=WORD_AT(0x774028),phase=WORD_AT(0x7de30c);
            const float twenty=20.f,five=5.f;float value;uint32_t shot=0x260000,own=0x270000;
            memset((uint8_t *)memory+a,0,2*0x2e8);WORD_AT(b+0x28)=0x80000000;
            WORD_AT(a+0x20)=0x8000000;WORD_AT(a+0x60)=0x54414e4b;WORD_AT(a+0x94)=0x281;WORD_AT(a+0x2c)=90;
            memcpy(&WORD_AT(a+0x1cc),&twenty,4);memcpy(&WORD_AT(a+0x1d8),&twenty,4);
            WORD_AT(0x79094c)=4;WORD_AT(0x774028)=0x30000;WORD_AT(0x7b0c48)=own;WORD_AT(0x7356d8)=0x220000;WORD_AT(0x7de30c)=7;
            memset((uint8_t *)memory+own,0,2*0x1584);memset((uint8_t *)memory+shot,0,0x200);
            WORD_AT(own+4)=0;WORD_AT(own+0x1584)=1;WORD_AT(own+0x1588)=UINT32_MAX;
            story_world_reset();story_tank_reset();
            CHECK(pc_story_network_world_key(a));WORD_AT(a+0x60)=0x4f544845;CHECK(!pc_story_network_world_key(a));WORD_AT(a+0x60)=0x54414e4b;
            story_world_reset();
            WORD_AT(0x76b140)=1;WORD_AT(0x78b58c)=0;g_esp=0x1800;WORD_AT(0x1804)=a;
            unsigned sends=npc_send_calls;pc_story_network_tank_update(tank_update_original);
            CHECK(tank_updates==1 && npc_send_calls==sends && g_esp==0x1804); /* asleep */
            WORD_AT(0x78b58c)=1;WORD_AT(0x78b594)=3;WORD_AT(0x78b59c)=77;memcpy(&WORD_AT(a+0x64),&five,4);memcpy(&WORD_AT(a+0x70),&twenty,4);
            g_esp=0x1800;pc_story_network_tank_update(tank_update_original);
            CHECK(tank_updates==2 && npc_send_calls==sends+1 && npc_sent_size==sizeof(StoryTank)+4);
            StoryTank s;memcpy(&s,npc_sent+4,sizeof s);CHECK(s.state==3 && s.timer==77 && s.position[0]==5.f && s.angles[1]==20.f && s.health==20.f);
            g_esp=0x1800;pc_story_network_tank_update(tank_update_original);CHECK(npc_send_calls==sends+1); /* same tick */
            WORD_AT(0x76b140)=2;story_tank_reset();WORD_AT(0x78b58c)=WORD_AT(0x78b594)=WORD_AT(0x78b59c)=0;
            memset(&WORD_AT(a+0x64),0,16);WORD_AT(0x7b0c7c)=0;
            g_esp=0x1800;pc_story_network_tank_update(tank_update_original);
            CHECK(tank_updates==3 && g_esp==0x1804 && !WORD_AT(0x78b594)); /* waits for the host */
            memcpy((uint8_t *)memory+0x32000,&s,sizeof s);WORD_AT(0x31000)=1;
            CHECK(story_tank_receive(0x31000,0x32000,0x1e,sizeof s) && !story_tank_state.serial); /* not the host */
            WORD_AT(0x31000)=0;story_tank_receive(0x31000,0x32000,0x1e,sizeof s);CHECK(story_tank_state.serial==s.serial);
            g_esp=0x1800;pc_story_network_tank_update(tank_update_original);
            memcpy(&value,&WORD_AT(a+0x64),4);
            CHECK(tank_updates==4 && tank_music==1 && WORD_AT(0x78b58c)==1 && WORD_AT(0x78b594)==3 && WORD_AT(0x78b59c)==77 && value==5.f);
            StoryTank bad=s;bad.serial+=9;bad.position[1]=NAN;memcpy((uint8_t *)memory+0x32000,&bad,sizeof bad);
            story_tank_receive(0x31000,0x32000,0x1e,sizeof bad);CHECK(story_tank_state.serial==s.serial);
            /* A small error is eased, never jumped. */
            s.serial++;s.position[0]=6.f;memcpy((uint8_t *)memory+0x32000,&s,sizeof s);story_tank_receive(0x31000,0x32000,0x1e,sizeof s);
            g_esp=0x1800;pc_story_network_tank_update(tank_update_original);memcpy(&value,&WORD_AT(a+0x64),4);CHECK(value>5.f && value<6.f);
            /* The host's hatch and wreck run the original steps once. */
            s.serial++;s.state=9;memcpy((uint8_t *)memory+0x32000,&s,sizeof s);story_tank_receive(0x31000,0x32000,0x1e,sizeof s);
            g_esp=0x1800;pc_story_network_tank_update(tank_update_original);CHECK(tank_steps==1 && !tank_step_damage && WORD_AT(0x78b594)==9);
            s.serial++;memcpy((uint8_t *)memory+0x32000,&s,sizeof s);story_tank_receive(0x31000,0x32000,0x1e,sizeof s);
            g_esp=0x1800;pc_story_network_tank_update(tank_update_original);CHECK(tank_steps==1);
            /* This guest owns role1 here: its hatch hit is reported, not applied. */
            WORD_AT(own+4)=UINT32_MAX;WORD_AT(own+0x1588)=0;WORD_AT(shot+0x158)=a;WORD_AT(shot+0x15c)=16;WORD_AT(shot+0x104)=0x220000+0xea0;
            memcpy(&WORD_AT(a+0x1cc),&twenty,4);sends=npc_send_calls;g_esp=0x1800;WORD_AT(0x1804)=shot;
            pc_story_network_tank_impact(tank_impact_original);memcpy(&value,&WORD_AT(a+0x1cc),4);
            CHECK(tank_impacts==1 && value==20.f && npc_send_calls==sends+1 && npc_sent_size==sizeof(StoryTankHit)+4);
            StoryTankHit h;memcpy(&h,npc_sent+4,sizeof h);CHECK(h.part==16 && h.target==0x54414e4b);
            WORD_AT(shot+0x104)=0x220000;g_esp=0x1800;pc_story_network_tank_impact(tank_impact_original);CHECK(npc_send_calls==sends+1); /* host's shot */
            /* This guest's grenade is sent once; the host's is shown once. */
            {
                const uint32_t modes=WORD_AT(0x4f9bac),flags=WORD_AT(0x4deb54+12*64),kept_time=WORD_AT(0x7de30c);
                const uint32_t mine=0x220000+0xea0,theirs=0x220000,launch=0x3400,wrec=0x261000,body=0x262000;
                memset((uint8_t *)memory+0x250000,0,23*0x29c);memset((uint8_t *)memory+0x220000,0,2*0xea0);memset((uint8_t *)memory+wrec,0,0x400);memset((uint8_t *)memory+body,0,0x800);
                WORD_AT(0x4f9bac)=0x250000;WORD_AT(0x250000+22*0x29c+0x6c)=12;WORD_AT(0x4deb54+12*64)=0x18040e;story_throw_reset();
                WORD_AT(mine)=body;WORD_AT(body+0x7c)=mine;WORD_AT(body+0x20)=8;WORD_AT(theirs)=body+0x400;WORD_AT(body+0x47c)=theirs;WORD_AT(body+0x420)=8;
                WORD_AT(wrec+0x30)=22;g_esp=launch;WORD_AT(launch+4)=body;WORD_AT(launch+8)=wrec;WORD_AT(launch+12)=0;WORD_AT(launch+16)=0;
                for(unsigned i=0;i<6;i++) WORD_AT(launch+20+i*4)=wrec+0x100+i*12;
                memcpy(&WORD_AT(wrec+0x100+17*4),&five,4);WORD_AT(launch+44)=1;WORD_AT(launch+48)=mine;WORD_AT(launch+52)=0;
                CHECK(story_shots_scope());sends=npc_send_calls;pc_story_network_launch(throw_original);
                CHECK(throws_local==1 && npc_send_calls==sends+1 && npc_sent_size==sizeof(StoryThrow)+4);
                StoryThrow w;memcpy(&w,npc_sent+4,sizeof w);CHECK(w.slot==1 && w.mode==22 && w.vectors[17]==5.f);
                g_esp=launch;WORD_AT(mine+0xa4+0x30)=22;pc_story_network_launch(throw_original);CHECK(npc_send_calls==sends+1);WORD_AT(mine+0xa4+0x30)=0; /* held weapon */
                g_esp=launch;WORD_AT(launch+4)=body+0x400;WORD_AT(launch+48)=theirs;pc_story_network_launch(throw_original);CHECK(npc_send_calls==sends+1); /* not ours */
                g_esp=launch;WORD_AT(wrec+0x30)=1;WORD_AT(launch+4)=body;WORD_AT(launch+48)=mine;pc_story_network_launch(throw_original);CHECK(npc_send_calls==sends+1); /* a bullet */
                memcpy((uint8_t *)memory+0x32000,&w,sizeof w);story_throw_receive(0x31000,0x32000,0x1e,sizeof w);CHECK(!story_throw_count); /* own echo */
                w.slot=0;memcpy((uint8_t *)memory+0x32000,&w,sizeof w);
                story_throw_receive(0x31000,0x32000,0x1e,sizeof w);story_throw_receive(0x31000,0x32000,0x1e,sizeof w);CHECK(story_throw_count==1);
                g_esp=0x3000;story_throw_frame();story_throw_frame();CHECK(throws_shown==1 && throw_mode==22 && throw_speed==5.f && g_esp==0x3000);
                w.serial++;w.vectors[3]=NAN;memcpy((uint8_t *)memory+0x32000,&w,sizeof w);story_throw_receive(0x31000,0x32000,0x1e,sizeof w);CHECK(!story_throw_count);
                story_throw_reset();WORD_AT(0x4f9bac)=modes;WORD_AT(0x4deb54+12*64)=flags;WORD_AT(0x7de30c)=kept_time;g_esp=0x1800;
            }
            /* Its own tank never hurts anyone on a guest. */
            WORD_AT(0x79000)=0x72000;WORD_AT(0x79004)=WORD_AT(0x79008)=a;WORD_AT(0x76b170)=0;CHECK(story_tank_damage(0x79000));
            WORD_AT(0x76b170)=1;CHECK(!story_tank_damage(0x79000));WORD_AT(0x76b170)=0;
            s.serial++;s.state=10;memcpy((uint8_t *)memory+0x32000,&s,sizeof s);story_tank_receive(0x31000,0x32000,0x1e,sizeof s);
            g_esp=0x1800;WORD_AT(0x1804)=a;pc_story_network_tank_update(tank_update_original);CHECK(tank_steps==2 && tank_step_damage && WORD_AT(0x78b594)==10);
            /* Host: the reported hit goes through the level's own routine once. */
            WORD_AT(0x76b140)=1;CHECK(!story_tank_damage(0x79000));WORD_AT(own+4)=0;WORD_AT(own+0x1588)=UINT32_MAX;
            WORD_AT(0x31000)=1;memcpy((uint8_t *)memory+0x32000,&h,sizeof h);
            const uint32_t table=WORD_AT(0x777244+0x124),table_flags=WORD_AT(0x77728c+0x124);WORD_AT(0x777244+0x124)=0;WORD_AT(0x77728c+0x124)=1;
            story_tank_receive(0x31000,0x32000,0x1e,sizeof h);CHECK(!story_tank_hit_count); /* unknown sender */
            WORD_AT(0x777244+0x124)=0x31000;
            story_tank_receive(0x31000,0x32000,0x1e,sizeof h);story_tank_receive(0x31000,0x32000,0x1e,sizeof h);CHECK(story_tank_hit_count==1);
            const unsigned impacts=tank_impacts;story_tank_hits_frame();CHECK(tank_impacts==impacts+1 && tank_impact_target==a && tank_impact_part==16);
            WORD_AT(shot+0x104)=0x220000+0xea0;g_esp=0x1800;WORD_AT(0x1804)=shot;
            pc_story_network_tank_impact(tank_impact_original);CHECK(tank_impacts==impacts+1 && g_esp==0x1804); /* counted by its owner */
            {
                /* The host accepts a grenade only for the sender's own slot. */
                const uint32_t modes=WORD_AT(0x4f9bac),flags=WORD_AT(0x4deb54+12*64);
                WORD_AT(0x4f9bac)=0x250000;WORD_AT(0x250000+22*0x29c+0x6c)=12;WORD_AT(0x4deb54+12*64)=0x18040e;story_throw_reset();
                StoryThrow w;memset(&w,0,sizeof w);w.magic=STORY_THROW_MAGIC;w.match=story_npc_match();w.slot=1;w.serial=1;w.mode=22;
                memcpy((uint8_t *)memory+0x32000,&w,sizeof w);story_throw_receive(0x31000,0x32000,0x1e,sizeof w);CHECK(story_throw_count==1);
                w.serial=2;w.slot=0;memcpy((uint8_t *)memory+0x32000,&w,sizeof w);story_throw_receive(0x31000,0x32000,0x1e,sizeof w);CHECK(story_throw_count==1);
                story_throw_reset();WORD_AT(0x4f9bac)=modes;WORD_AT(0x4deb54+12*64)=flags;
            }
            WORD_AT(0x777244+0x124)=table;WORD_AT(0x77728c+0x124)=table_flags;
            story_tank_reset();memcpy((uint8_t *)memory+a,kept,sizeof kept);WORD_AT(0x31000)=0;WORD_AT(0x76b140)=2;
            WORD_AT(0x79094c)=scene;WORD_AT(0x7b0c48)=contexts;WORD_AT(0x7356d8)=actors;WORD_AT(0x774028)=node;WORD_AT(0x7de30c)=phase;
            WORD_AT(0x78b58c)=WORD_AT(0x78b594)=WORD_AT(0x78b59c)=0;story_world_reset();
        }
        /* Never choose between duplicate authored keys by local pool order. */
        WORD_AT(a+0x28)=WORD_AT(b+0x28)=0;CHECK(!pc_story_network_world_entity(key));
        online_mode=PC_ONLINE_ARCADE;CHECK(!pc_story_network_world_key(a));
        /* The shared Online pickup must clamp in32bits before writing signed16,
           including overfull dual clips and recovery from negative reserves. */
        const uint32_t reserve=0x50000+0x61e + 3*2,entry=0x4ea3f8+3*0xe0;
        WORD_AT(entry)=32767;WORD_AT(entry+8)=0;ammo_loaded=0;
        *(int16_t *)((uint8_t *)memory+reserve)=32760;
        g_esp=0x1800;WORD_AT(g_esp+4)=0x50000;WORD_AT(g_esp+8)=3;WORD_AT(g_esp+12)=100;
        pc_network_ammo_pickup(frame_original);
        CHECK(g_esp==0x1804 && g_eax==7 && *(int16_t *)((uint8_t *)memory+reserve)==32767);
        WORD_AT(entry)=16;ammo_loaded=32;g_esp=0x1800;pc_network_ammo_pickup(frame_original);
        CHECK(!g_eax && *(int16_t *)((uint8_t *)memory+reserve)==32767);
        *(int16_t *)((uint8_t *)memory+reserve)=112;
        g_esp=0x1800;pc_network_ammo_pickup(frame_original);
        CHECK(!g_eax && *(int16_t *)((uint8_t *)memory+reserve)==112);
        *(int16_t *)((uint8_t *)memory+reserve)=-16;WORD_AT(entry)=100;ammo_loaded=10;
        g_esp=0x1800;pc_network_ammo_pickup(frame_original);CHECK(g_eax==90 && *(int16_t *)((uint8_t *)memory+reserve)==90);
        WORD_AT(0x76b108)=0;g_esp=0x1800;const unsigned originals=failure_original_calls;
        pc_network_ammo_pickup(frame_original);CHECK(failure_original_calls==originals+1);
    }
#endif
#ifdef _WIN32
    {
        /* Payload readiness includes live ownership in both directions and
           stops at the accepted ending stage before scene teardown. */
        WORD_AT(0x76b108)=1;WORD_AT(0x79094c)=2;WORD_AT(0x790950)=1;
        WORD_AT(0x7b0c48)=0x6000;WORD_AT(0x6000)=0;WORD_AT(0x6014)=0x74000;
        WORD_AT(0x74150)=0x6000;WORD_AT(0x7407c)=0x50000;WORD_AT(0x50000)=0x74000;
        WORD_AT(0x74028)=0;online_mode=PC_ONLINE_ARCADE;
        unsigned calls=failure_original_calls;g_esp=0x1800;pc_network_player_payload(frame_original);
        CHECK(failure_original_calls==calls+1);
        WORD_AT(0x74028)=0x80000000;g_esp=0x1800;pc_network_player_payload(frame_original);
        CHECK(failure_original_calls==calls+1 && g_esp==0x1804);
        WORD_AT(0x74028)=0;WORD_AT(0x50000)=0;g_esp=0x1800;pc_network_player_payload(frame_original);
        CHECK(failure_original_calls==calls+1);
        WORD_AT(0x50000)=0x74000;online_mode=PC_ONLINE_STORY;story_pending_stage=2;
        g_esp=0x1800;pc_network_player_payload(frame_original);CHECK(failure_original_calls==calls+1);
    }
#endif
#ifdef _WIN32
    {
        /* Rewards must not rebuild party ownership from the frontend's16 slots. */
        uint8_t *config=(uint8_t *)memory+0x9000;
        memset(config,0,0xa0);config[0]=2;config[1]=1;config[4]=0x5a;
        config[0x54]=2;config[0x55]=10;config[0x56]=2;config[0x57]=1;
        WORD_AT(0x9058)=0x80008;
        *(int16_t *)((uint8_t *)memory+0x4d1ac6)=2;
        online_mode=PC_ONLINE_STORY;WORD_AT(0x76b108)=1;WORD_AT(0x76b140)=1;WORD_AT(0x76b1a4)=10;
        g_esp=0x1800;WORD_AT(g_esp)=0;CHECK(pc_story_network_prepare(0x9000));
        ((uint8_t *)memory)[0x7de400]=16;((uint8_t *)memory)[0x7de401]=1;
        config[0]=16;config[4]=0;const unsigned prior_broadcasts=story_broadcasts;
        g_esp=0x1800;WORD_AT(g_esp)=0x65cdc;CHECK(pc_story_network_prepare(0x9000));
        CHECK(config[0]==2 && config[1]==1 && config[4]==0x5a && story_broadcasts==prior_broadcasts+1);
        story_load_header[0]=5;g_esp=0x1800;CHECK(!pc_story_network_prepare(0x9000));
        CHECK(story_broadcasts==prior_broadcasts+1);
        /* Captured unlock-page GO rebuilt16 Arcade humans and old scene24.
           The production serializer boundary must build the next Story config
           without recursively broadcasting or incrementing GO's generation. */
        story_load_header[0]=2;story_load_header[1]=1;
        story_lobby_mission=0;story_lobby_difficulty=1;story_pending_stage=3;
        WORD_AT(0x79094c)=106;WORD_AT(0x76b1a4)=15;WORD_AT(0x78ad2c)=13;
        uint8_t *go=(uint8_t *)memory+0x78ad58;memset(go,0,0xa0);
        go[0]=16;go[1]=1;go[0x54]=24;go[0x55]=10;go[0x56]=2;WORD_AT(0x78adb0)=0x20000000;
        *(int16_t *)((uint8_t *)memory+0x4d1b0a)=3;
        const unsigned factories_before=story_factories,broadcasts_before=story_broadcasts,generation_before=story_generation;
        factory_reward_go=1;g_esp=0x1800;WORD_AT(g_esp)=0x2d3980;
        CHECK(pc_story_network_prepare(0x78ad58));factory_reward_go=0;
        CHECK(go[0]==2 && go[1]==1 && go[0x54]==3 && go[0x57]==1);
        CHECK(story_lobby_mission==1 && story_pending_stage==1 && story_factories==factories_before+1);
        CHECK(story_broadcasts==broadcasts_before && story_generation==generation_before);
        WORD_AT(0x76b1a4)=10;g_esp=0x1800;WORD_AT(g_esp)=0x2d398d;
        CHECK(pc_story_network_prepare(0x78ad58) && story_factories==factories_before+1);
        WORD_AT(0x76b140)=2;WORD_AT(0x76b1a4)=15;story_lobby_mission=0;story_pending_stage=3;
        CHECK(pc_story_network_prepare(0x78ad58) && story_lobby_mission==1 && story_pending_stage==1);
        /* After mission13 there is no next config: both peers leave rewards for
           the retained lobby instead of the offline credits scene. */
        story_pending_stage=3;story_lobby_mission=11;WORD_AT(0x79094c)=106;WORD_AT(0x7de458)=0;
        WORD_AT(0x76b140)=1;WORD_AT(0x774178)=1;WORD_AT(0x761c48)=0x4500;marker=0;g_esp=0x1800;
        CHECK(!pc_story_network_campaign_end() && !marker && !story_leave_destination);
        story_lobby_mission=12;WORD_AT(0x76b140)=2;
        CHECK(!pc_story_network_campaign_end() && !marker);
        WORD_AT(0x76b140)=1;
        CHECK(pc_story_network_campaign_end() && marker==62 && g_esp==0x1800);
        CHECK(story_leave_destination==1 && story_lobby_return_pending && WORD_AT(0x78ad20)==13);
        CHECK(!WORD_AT(0x774178) && !story_leave_exit_depth);
        marker=0;CHECK(pc_story_network_campaign_end() && !marker);
        WORD_AT(g_esp)=0x69518;pc_story_network_stage_builder(leave_stage_original);
        CHECK(leave_stage_flags==0x800000 && !WORD_AT(0x7de458) && g_esp==0x1804);
        story_leave_destination=0;g_esp=0x1800;WORD_AT(g_esp)=0x69518;
        pc_story_network_stage_builder(leave_stage_original);CHECK(!leave_stage_flags);
        g_esp=0x1800;marker=0;pc_story_network_result_action(sub_002EC650_gen,0u);
        CHECK(marker==62 && story_leave_destination==1 && !story_rewards_exit_depth && g_esp==0x1804);
        story_leave_destination=0;story_lobby_return_pending=0;
        WORD_AT(0x76b140)=2;marker=0;g_esp=0x1800;pc_story_network_return_lobby(sub_002CBBA0);
        CHECK(marker==62 && story_leave_destination==1 && g_esp==0x1804);
        story_leave_destination=0;story_lobby_return_pending=0;story_lobby_mission=0;
        /* Only a validated first-mission gameplay->ending handoff records
           this peer's local profile; retries/rewards/failure/host do not. */
        WORD_AT(0x76b140)=2;story_lobby_mission=0;story_pending_stage=1;
        WORD_AT(0x79094c)=2;WORD_AT(0x7de458)=0x80008;WORD_AT(0x7de45c)=0x2000000;
        WORD_AT(0x790950)=2;WORD_AT(0x7b0c48)=0x6000;WORD_AT(0x7356d8)=0x50000;
        WORD_AT(0x7bedc0+0x1f54)=1;const unsigned old_records=reward_records;
        g_esp=0x1800;story_rewards_record(0,2);
        CHECK(reward_records==old_records+1 && g_esp==0x1800 && WORD_AT(0x7de45c)==0x2000000);
        story_pending_stage=2;story_rewards_record(0,2);CHECK(reward_records==old_records+1);
        story_pending_stage=1;story_rewards_record(0,3);story_rewards_record(1,2);
        WORD_AT(0x76b140)=1;story_rewards_record(0,2);CHECK(reward_records==old_records+1);
        /* The previously unwrapped initial rewards Continue must not open the
           guest's empty unlock dialog. Host and offline actions still run. */
        story_pending_stage=3;story_lobby_mission=0;WORD_AT(0x79094c)=106;WORD_AT(0x76b140)=2;
        /* Show original local rewards first; final confirmation rebuilds the
           same descriptor as waiting and never calls frontend GO. */
        reward_count=7;WORD_AT(0x75fd88)=0;marker=0;g_esp=0x1800;
        story_rewards_build();CHECK(marker==64 && !story_rewards_waiting && g_esp==0x1804);
        marker=0;g_esp=0x1800;story_rewards_tick();CHECK(marker==66 && g_esp==0x1804);
        marker=0;g_esp=0x1800;story_rewards_page();CHECK(marker==65 && g_esp==0x1804);
        WORD_AT(0x75fd88)=6;marker=0;const unsigned old_refreshes=reward_refreshes;
        g_esp=0x1800;story_rewards_page();CHECK(!marker && g_esp==0x1804);
        CHECK(WORD_AT(0x75fd88)==9 && reward_refreshes==old_refreshes+1);
        reward_wait_build=1;g_esp=0x1800;WORD_AT(g_esp+4)=0x4000;
        story_rewards_build();reward_wait_build=0;
        CHECK(g_esp==0x1804 && reward_wait_rows==1 && reward_wait_panels==1 && WORD_AT(0x4218)==1);
        marker=0;g_esp=0x1800;story_rewards_page();CHECK(!marker && g_esp==0x1804);
        g_esp=0x1800;story_rewards_tick();CHECK(!marker && g_esp==0x1804);
        CHECK(reward_refreshes==old_refreshes+1);
        reward_count=0;
        WORD_AT(0x76b140)=1;marker=0;g_esp=0x1800;story_rewards_build();CHECK(marker==64 && g_esp==0x1804);
        g_esp=0x1800;story_rewards_page();CHECK(marker==65 && g_esp==0x1804);
        g_esp=0x1800;story_rewards_tick();CHECK(marker==66 && g_esp==0x1804);
        WORD_AT(0x76b140)=2;
        marker=0;g_esp=0x1800;story_rewards_continue();CHECK(!marker && g_esp==0x1804);
        g_esp=0x1800;WORD_AT(g_esp+12)=0x20;WORD_AT(g_esp+20)=0x2eb0a0;
        CHECK(story_result_button(reward_row_original) && reward_rows==1 && g_esp==0x1804);
        CHECK(WORD_AT(0x180c)==0x20);
        WORD_AT(0x76b140)=1;g_esp=0x1800;story_rewards_continue();CHECK(marker==61 && g_esp==0x1804);
        marker=0;story_load_header[0]=2;story_load_header[1]=1;g_esp=0x1800;
        pc_story_network_result_action(sub_002EC650_gen,0u);CHECK(marker==63 && g_esp==0x1804);
        marker=0;WORD_AT(0x76b140)=2;g_esp=0x1800;
        pc_story_network_result_action(sub_002EC650_gen,0u);CHECK(!marker && g_esp==0x1804);
        WORD_AT(0x76b140)=1;story_load_header[0]=16;g_esp=0x1800;
        pc_story_network_result_action(sub_002EC650_gen,0u);CHECK(!marker && g_esp==0x1804);
        story_load_header[0]=2;marker=0;g_esp=0x1800;
        pc_story_network_result_action(sub_00065470_gen,0u);CHECK(marker==62 && g_esp==0x1804);
        CHECK(!story_rewards_exit_depth);
        marker=0;online_mode=PC_ONLINE_ARCADE;WORD_AT(0x76b140)=2;
        g_esp=0x1800;story_rewards_continue();CHECK(marker==61 && g_esp==0x1804);
        g_esp=0x1800;story_rewards_build();CHECK(marker==64 && g_esp==0x1804);
        g_esp=0x1800;story_rewards_page();CHECK(marker==65 && g_esp==0x1804);
        g_esp=0x1800;story_rewards_tick();CHECK(marker==66 && g_esp==0x1804);
    }
    /* In-progress joins arrive at the native phase12 pending-copy boundary.
       They must enter Story startup and adopt the host's prior reload epoch. */
    {
        online_mode=PC_ONLINE_STORY;WORD_AT(0x76b108)=1;WORD_AT(0x76b140)=2;
        WORD_AT(0x76b1a4)=12;WORD_AT(0x79094c)=101;WORD_AT(0x4d1ac6)=2;
        uint8_t *config=(uint8_t *)memory+0x78ad58;
        config[0]=2;config[1]=1;config[2]=0;config[0x54]=2;
        config[0x55]=10;config[0x56]=2;config[0x57]=0;WORD_AT(0x78adb0)=0x80008;
        g_esp=0x1800;WORD_AT(g_esp)=0x2d398d;
        CHECK(pc_story_network_prepare(0x78ad58) && story_pending_stage==1 && story_rejoin_pending);
        pc_story_network_activate();CHECK(story_rejoin_nonce && !story_reload_epoch);
        memcpy((uint8_t *)memory+0x7de400,config,0xa0);
        WORD_AT(0x79094c)=2;WORD_AT(0x76b1a4)=15;WORD_AT(0x774028)=0x30000;
        WORD_AT(0x30000)=1;story_rejoin_sent=0;g_esp=0x1800;
        const unsigned sent=npc_send_calls;
        story_rejoin_frame();CHECK(npc_send_calls==sent+1);
        StoryRejoin join;memcpy(&join,npc_sent+4,sizeof join);
        CHECK(join.magic==STORY_REJOIN_MAGIC && join.epoch==UINT32_MAX && join.peer==1);
        story_rejoin_frame();CHECK(npc_send_calls==sent+1); /* Bounded retry. */
        WORD_AT(0x76b140)=1;WORD_AT(0x30000)=0;WORD_AT(0x31000)=1;
        WORD_AT(0x77728c+0x124)=1;WORD_AT(0x777244+0x124)=0x31000;
        WORD_AT(0x7b0c48)=0x6000;
        const float anchor[3]={10.f,20.f,30.f},heading=1.25f;
        memcpy((uint8_t *)memory+0x60b4,anchor,sizeof anchor);memcpy((uint8_t *)memory+0x6100,&heading,4);
        story_reload_epoch=7;memcpy((uint8_t *)memory+0x190000,&join,sizeof join);
        story_throw_seen[0]=story_throw_seen[1]=story_tank_hits_seen[1]=5;
        CHECK(story_rejoin_receive(0x31000,0x190000,0x1e,sizeof join));
        CHECK(!story_throw_seen[1] && !story_tank_hits_seen[1] && story_throw_seen[0]==5);story_throw_seen[0]=0;
        memcpy(&join,npc_sent+4,sizeof join);CHECK(join.epoch==7 && join.position[0]==10.f && join.heading==heading);
        WORD_AT(0x76b140)=2;WORD_AT(0x30000)=1;WORD_AT(0x31000)=0;WORD_AT(0x774040)=0;
        story_reload_epoch=0;story_rejoin_pending=1;
        const unsigned nonce=join.nonce;join.nonce=nonce+1;
        memcpy((uint8_t *)memory+0x190000,&join,sizeof join);
        CHECK(story_rejoin_receive(0x31000,0x190000,0x1e,sizeof join));
        CHECK(story_rejoin_pending && !story_reload_epoch);
        join.nonce=nonce;memcpy((uint8_t *)memory+0x190000,&join,sizeof join);
        WORD_AT(0x31000)=2;story_rejoin_receive(0x31000,0x190000,0x1e,sizeof join);
        CHECK(story_rejoin_pending && !story_reload_epoch);
        WORD_AT(0x31000)=0;story_rejoin_receive(0x31000,0x190000,0x1e,sizeof join);
        CHECK(!story_rejoin_pending && story_reload_epoch==7 && story_context_start_pending);
        CHECK(story_rejoin_pose_valid && story_rejoin_position[2]==30.f);
        join.epoch=8;memcpy((uint8_t *)memory+0x190000,&join,sizeof join);
        story_rejoin_receive(0x31000,0x190000,0x1e,sizeof join);
        CHECK(story_reload_epoch==7); /* A completed bootstrap cannot be replayed. */
        /* After bootstrap, host reloads use the adopted epoch.
           Checkpoint metadata uses the adopted identity too. */
        const StoryCheckpoint checkpoint={STORY_CHECKPOINT_MAGIC,story_npc_match(),1,3,7,8,0,0,0};
        story_checkpoint_reset();memcpy((uint8_t *)memory+0x190000,&checkpoint,sizeof checkpoint);
        CHECK(story_checkpoint_receive(0x31000,0x190000,0x1e,sizeof checkpoint));
        CHECK(story_checkpoint_pending.serial==1);
        StoryRestart reload={STORY_RESTART_MAGIC,story_npc_match(),8,8};
        story_checkpoint_serial=1;WORD_AT(0x75f5d0)=0x130000;WORD_AT(0x130004)=8;
        memcpy((uint8_t *)memory+0x190000,&reload,sizeof reload);
        const unsigned prior_reloads=restart_calls;g_esp=0x1800;
        CHECK(story_restart_receive(0x31000,0x190000,0x1e,sizeof reload));
        CHECK(story_reload_epoch==8 && restart_calls==prior_reloads+1 && !story_rejoin_pose_valid);
        story_checkpoint_reset();
        story_reload_epoch=0;story_rejoin_pending=0;story_rejoin_pose_valid=0;
    }
    /* The exact network departure is not a Story death. Other death callers,
       local bodies and malformed/non-human contexts still execute the title. */
    {
        online_mode=PC_ONLINE_STORY;story_lobby_mission=0;story_pending_stage=1;
        WORD_AT(0x76b108)=1;WORD_AT(0x76b140)=1;WORD_AT(0x76b1a4)=15;
        WORD_AT(0x79094c)=2;WORD_AT(0x7de458)=0x80008;
        ((uint8_t *)memory)[0x7de400]=2;WORD_AT(0x7b0c48)=0x6000;
        const uint32_t remote=0x6000+0x1584;
        WORD_AT(remote)=1;WORD_AT(remote+4)=UINT32_MAX;WORD_AT(remote+0x14)=0x90000;
        WORD_AT(0x90150)=remote;WORD_AT(0x5000)=0x90000;
        g_esp=0x1800;WORD_AT(g_esp)=0x35c199;WORD_AT(g_esp+4)=0x5000;
        unsigned old_calls=failure_original_calls;
        pc_story_network_departure_death(frame_original);
        CHECK(g_esp==0x1804 && failure_original_calls==old_calls && WORD_AT(remote+0x114)==16);
        WORD_AT(0x77728c+0x124)=0;CHECK(story_departed_context(remote));
        g_esp=0x1800;WORD_AT(g_esp+4)=remote;
        pc_story_failure_trace(frame_original,0xd50e0);
        CHECK(g_esp==0x1804 && failure_original_calls==old_calls);
        /* Checkpoint/level constructors may restore state/body directly. */
        WORD_AT(0x790950)=2;WORD_AT(remote+0x114)=2;WORD_AT(0x90028)=0x161;
        story_departed_frame();
        CHECK(WORD_AT(remote+0x114)==16 && WORD_AT(0x90028)==0x100 && retired_bodies==1);
        story_departed_frame();CHECK(retired_bodies==1); /* Stable retired body. */
        /* Missing departed inventory must not block the remaining peer. */
        WORD_AT(0x790950)=2;WORD_AT(0x6000)=0;WORD_AT(0x6004)=0;
        WORD_AT(0x6014)=0x91000;WORD_AT(0x91150)=0x6000;
        WORD_AT(0x9107c)=0x92000;WORD_AT(0x92000)=0x91000;WORD_AT(0x91028)=0;
        WORD_AT(remote+0x14)=0;
        g_esp=0x1800;pc_network_player_payload(frame_original);
        CHECK(failure_original_calls==old_calls+1);++old_calls;
        WORD_AT(0x77728c+0x124)=1;CHECK(!story_departed_context(remote));
        g_esp=0x1800;pc_network_player_payload(frame_original);
        CHECK(failure_original_calls==old_calls); /* Active missing body still blocks. */
        WORD_AT(remote+0x14)=0x90000;
        g_esp=0x1800;WORD_AT(g_esp+4)=0x5000;WORD_AT(g_esp)=0xbac05;
        pc_story_network_departure_death(frame_original);
        CHECK(failure_original_calls==old_calls+1);
        g_esp=0x1800;WORD_AT(g_esp)=0x35c199;WORD_AT(remote+4)=0;
        pc_story_network_departure_death(frame_original);
        CHECK(failure_original_calls==old_calls+2);
        g_esp=0x1800;WORD_AT(remote+4)=UINT32_MAX;WORD_AT(0x90150)=0;
        pc_story_network_departure_death(frame_original);
        CHECK(failure_original_calls==old_calls+3);
        g_esp=0x1800;WORD_AT(0x90150)=remote;online_mode=PC_ONLINE_ARCADE;
        pc_story_network_departure_death(frame_original);
        CHECK(failure_original_calls==old_calls+4);
        online_mode=PC_ONLINE_STORY;
    }
    /* Game Over Quit uses the abort destination before its stock campaign
       scheduler, for either role and independently of the current menu port. */
    {
        online_mode=PC_ONLINE_STORY;story_lobby_mission=0;story_pending_stage=1;
        WORD_AT(0x7de458)=0x80008;WORD_AT(0x7de400)=0x102;
        WORD_AT(0x76b108)=1;WORD_AT(0x76b1a4)=15;WORD_AT(0x79094c)=2;
        WORD_AT(0x761bbc)=0x4000;WORD_AT(0x761c48)=0x4500;
        WORD_AT(0x7ba9e0)=3;WORD_AT(0x7de45c)=0;
        for(unsigned role=1;role<=2;role++) {
            WORD_AT(0x76b140)=role;WORD_AT(0x774178)=1;
            story_context_start_pending=1;story_rewards_tracking=1;
            g_esp=0x1800;marker=0;
            pc_story_network_result_action(sub_002EAF60_gen,0u);
            CHECK(g_esp==0x1804 && !g_eax && marker==(role==1?62u:74u));
            CHECK(story_leave_destination==(role==1?1u:2u));
            CHECK(story_lobby_return_pending==(role==1));
            CHECK(WORD_AT(0x78ad20)==(role==1?13u:2u));
            CHECK(!story_context_start_pending && !story_rewards_tracking && !story_leave_exit_depth);
            CHECK(WORD_AT(0x774178)==(role==1?0u:1u));
            story_leave_destination=0;story_lobby_return_pending=0;
        }
        /* Successful result Continue, other modes and later stages stay stock. */
        WORD_AT(0x76b140)=1;WORD_AT(0x7de45c)=0x8000;
        g_esp=0x1800;marker=0;pc_story_network_result_action(sub_002EAF60_gen,0u);
        CHECK(marker==84 && g_esp==0x1804 && !story_leave_destination);
        WORD_AT(0x7de45c)=0;online_mode=PC_ONLINE_ARCADE;
        g_esp=0x1800;marker=0;pc_story_network_result_action(sub_002EAF60_gen,0u);
        CHECK(marker==84 && g_esp==0x1804 && !story_leave_destination);
        online_mode=PC_ONLINE_STORY;story_pending_stage=2;
        g_esp=0x1800;marker=0;pc_story_network_result_action(sub_002EAF60_gen,0u);
        CHECK(marker==84 && g_esp==0x1804 && !story_leave_destination);
    }
    /* Abort never invokes the original confirmed callback (which records
       completion). Host keeps transport, guest retires only its own session. */
    {
        online_mode=PC_ONLINE_STORY;story_lobby_mission=0;story_pending_stage=1;
        WORD_AT(0x7de458)=0x80008;WORD_AT(0x7de400)=0x102;story_load_header[0]=2;
        WORD_AT(0x76b108)=1;WORD_AT(0x76b1a4)=15;WORD_AT(0x79094c)=2;
        WORD_AT(0x76b140)=1;story_context_start_pending=1;
        WORD_AT(0x761bbc)=0x4000;WORD_AT(0x761c48)=0x4500;WORD_AT(0x774178)=1;
        g_esp=0x1800;marker=0;
        WORD_AT(g_esp+4)=0x4000;WORD_AT(0x418c)=0x41;story_leave_confirm();
        CHECK(marker==76 && g_esp==0x1804 && !story_leave_destination);
        g_esp=0x1800;
        WORD_AT(g_esp+4)=0x4000;WORD_AT(0x418c)=0x40;story_leave_confirm();
        CHECK(g_esp==0x1804 && marker==62 && story_leave_destination==1);
        CHECK(WORD_AT(0x78ad20)==13 && !story_context_start_pending && !WORD_AT(0x774178));
        CHECK(!next_menu && !story_leave_exit_depth);
        WORD_AT(0x76b140)=2;g_esp=0x1800;marker=0;
        pc_story_network_return_lobby(sub_002CBBA0);
        CHECK(marker==62 && g_esp==0x1804 && story_leave_destination==1);
        /* Stock frontend constructor must finish creating its root first. */
        WORD_AT(0x79094c)=101;WORD_AT(0x7613e4)=0x8000;
        g_esp=0x1800;WORD_AT(g_esp+4)=0;WORD_AT(g_esp+8)=0x789e80;
        pc_story_network_rewards_menu(reward_page_original);
        CHECK(story_leave_destination==1 && marker==65);
        g_esp=0x1800;WORD_AT(g_esp+4)=0x8000;WORD_AT(g_esp+8)=0x4e99d4;
        pc_story_network_rewards_menu(exit_factory_original);
        CHECK(exit_factory_target==0x4e99d4 && WORD_AT(0x76b1a4)==12 && !story_lobby_return_build);
        CHECK(!story_leave_destination && !story_pending_stage && online_mode==PC_ONLINE_STORY);
        CHECK(WORD_AT(0x1808)==0x4e99d4 && !leave_disconnects);
        story_pending_stage=1;WORD_AT(0x79094c)=2;WORD_AT(0x76b140)=2;WORD_AT(0x76b1a4)=15;
        g_esp=0x1800;WORD_AT(g_esp+4)=0x4000;WORD_AT(0x418c)=0x40;story_leave_confirm();
        CHECK(marker==74 && g_esp==0x1804 && story_leave_destination==2 && WORD_AT(0x78ad20)==2);
        WORD_AT(0x79094c)=101;g_esp=0x1800;
        WORD_AT(g_esp+4)=0x8000;WORD_AT(g_esp+8)=0x5238f0;
        pc_story_network_rewards_menu(exit_factory_original);
        CHECK(exit_factory_target==0x524598);
        CHECK(!story_leave_destination && !story_pending_stage && leave_disconnects==1);
        CHECK(online_mode==PC_ONLINE_NONE && g_esp==0x1804 && WORD_AT(0x1808)==0x5238f0);
        /* Unplanned host loss uses the stock full disconnect scheduler. */
        online_mode=PC_ONLINE_STORY;story_pending_stage=1;WORD_AT(0x79094c)=2;
        g_esp=0x1800;pc_story_network_disconnect_exit(reward_page_original);
        CHECK(story_leave_destination==2 && WORD_AT(0x78ad20)==2 && marker==65 && g_esp==0x1804);
        story_leave_destination=0;online_mode=PC_ONLINE_ARCADE;WORD_AT(0x78ad20)=9;
        g_esp=0x1800;pc_story_network_disconnect_exit(reward_page_original);
        CHECK(!story_leave_destination && WORD_AT(0x78ad20)==9 && g_esp==0x1804);
        g_esp=0x1800;pc_story_network_return_lobby(reward_page_original);
        CHECK(marker==65 && g_esp==0x1804);
        /* The real original17 dispatcher must complete before guest Ready.
           Normal frontend17 outside this owned return stays unmodified. */
        online_mode=PC_ONLINE_STORY;WORD_AT(0x79094c)=101;WORD_AT(0x76b140)=2;
        WORD_AT(0x76b1a4)=17;story_lobby_return_pending=0;CHECK(!story_lobby_member());
        story_lobby_return_pending=1;CHECK(story_lobby_member());
        WORD_AT(0x4004)=0x4e99d4;WORD_AT(0x402c)=0x8000;
        WORD_AT(0x774028)=0x30000;((uint8_t *)memory)[0x302fa]=1;
        WORD_AT(0x6b94d8)=0;g_esp=0x1800;WORD_AT(g_esp+4)=0x4000;
        story_lobby_run_tick(reward_page_original,0x4e99d4);
        CHECK(lobby_return_dispatches==1 && lobby_return_resets==1 && WORD_AT(0x76b1a4)==12);
        CHECK(!story_lobby_return_pending && g_esp==0x1804);
    }
#endif
#ifdef _WIN32
    campaign_lifecycle_matrix();
    campaign_tools_matrix();
    campaign_human_animation_matrix();
#endif
    puts("PASS: Story host controls and campaign lifecycle for thirteen missions with two, three and four players");
    return 0;
}
