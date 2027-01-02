#ifndef TSFP_PC_REPORT_H
#define TSFP_PC_REPORT_H
#include <stdint.h>
/* Player-made problem reports (F8 in an online Story match). One folder per
 * report in TSFP_REPORT_DIR: one picture plus values and the recorded lines
 * around that moment. Without that variable the tool is off.
 * Callers never wait for files or image scaling; one writer thread does both.
 * This unit knows no guest memory: the game thread hands over finished text. */
enum { PC_REPORT_LINE=640,PC_REPORT_VALUES=16384,PC_REPORT_CATEGORIES=5 };
struct PcDeveloperLine;
typedef struct PcReportEvent { uint32_t id; unsigned category; } PcReportEvent; /* category 0: a new report */

/* Game thread. Times are milliseconds of pc_report_clock(). */
uint64_t pc_report_clock(void);
void pc_report_session(int active,uint32_t match);      /* every game frame */
void pc_report_history(const char *line,uint64_t ms);
int  pc_report_take(PcReportEvent *out);                /* this player's events, to apply and send */
int  pc_report_begin(uint32_t id,int local,const char *values,uint64_t ms);
void pc_report_category(uint32_t id,unsigned category);
void pc_report_poll(uint64_t ms);

/* Any thread. */
int  pc_report_available(void);
int  pc_report_request(void);                           /* 0: no match, or too soon/too many */
int  pc_report_request_after(unsigned presents);        /* take the picture that many frames later */
int  pc_report_image_done(uint32_t id);                 /* also after a failure or 2 s */
void pc_report_shutdown(void);                          /* at exit: writes queued work, ends the writer for good */

/* Window thread: 1 means the key belongs to the report tool. */
int  pc_report_key(unsigned key,int down,int repeat,int typing);
/* Render thread: picker and notices, then the picture right before present. */
unsigned pc_report_lines(unsigned width,unsigned height,struct PcDeveloperLine *out,unsigned capacity);
void pc_report_capture(int (*readback)(void *,uint32_t,uint32_t *,uint32_t *));
#endif
