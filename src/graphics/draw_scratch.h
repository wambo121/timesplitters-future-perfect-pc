#ifndef TSFP_DRAW_SCRATCH_H
#define TSFP_DRAW_SCRATCH_H
/* Reusable per-draw staging memory. A level issues well over a thousand draws
 * a frame and each used to take up to five heap round trips. Every purpose has
 * its own slot; a slot's bytes stay valid until the same thread asks for that
 * slot again, so the caller must not free them or keep them past the draw.
 * Contents are undefined unless `clear` is set. NULL: overflow or no memory. */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

enum d3d8_draw_slot {
    D3D8_DRAW_GATHER, D3D8_DRAW_REBASE, D3D8_DRAW_EXPAND, D3D8_DRAW_LIST,
    D3D8_DRAW_LOOP, D3D8_DRAW_INLINE, D3D8_DRAW_CONVERT, D3D8_DRAW_USED, D3D8_DRAW_MAP,
    D3D8_DRAW_SLOTS
};

static inline void *d3d8_draw_scratch(enum d3d8_draw_slot slot, size_t count,
                                      size_t size, int clear)
{
#ifdef _MSC_VER
    static __declspec(thread) struct { void *data; size_t bytes; } slots[D3D8_DRAW_SLOTS];
#else
    static _Thread_local struct { void *data; size_t bytes; } slots[D3D8_DRAW_SLOTS];
#endif
    size_t bytes, room = 4096;

    if (!count || !size || count > SIZE_MAX / 2 / size)
        return NULL;
    bytes = count * size;
    if (bytes > slots[slot].bytes) {
        void *data;
        while (room < bytes)
            room *= 2;
        data = malloc(room);
        if (!data)
            return NULL;
        free(slots[slot].data);
        slots[slot].data = data;
        slots[slot].bytes = room;
    }
    if (clear)
        memset(slots[slot].data, 0, bytes);
    return slots[slot].data;
}
#endif
