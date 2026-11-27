#include "types.h"
typedef struct { u8 pad[0x10]; u8 w; u8 pad2[0xf]; u8 items[1]; } S;
void *Battle_GetTileSearchNode(S *s, s32 x, s32 y)
{
    return s->items + (y * s->w + x) * 6;
}
