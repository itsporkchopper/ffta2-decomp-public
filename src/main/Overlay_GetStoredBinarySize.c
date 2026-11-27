#include "types.h"

typedef struct {
    u32 pad[2];
    u32 f8;
    u32 pad2[4];
    u32 lo : 24;
    u32 hi : 8;
} S;

u32 Overlay_GetStoredBinarySize(S *s)
{
    if (s->hi & 1) {
        return s->lo;
    }
    return s->f8;
}
