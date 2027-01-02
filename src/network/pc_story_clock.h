#ifndef PC_STORY_CLOCK_H
#define PC_STORY_CLOCK_H
#include <stdint.h>
/* Ticks between two readings of the game clock 7DE318. A guest's clock follows
   the host and can step back a tick or two while the line is slow. An unsigned
   difference would then call the newest event ancient and drop it. A step back
   of up to a second counts as no time; a larger one is a new timeline, so
   everything remembered from before it stays old. */
static inline uint32_t story_elapsed(uint32_t now,uint32_t then)
{
    const int32_t ticks=(int32_t)(now-then);
    return ticks<0 && ticks>=-60?0u:(uint32_t)ticks;
}
#endif
