#include "types.h"

typedef struct {
    u8 pad0[0x94];
    u8 h94[4];
    u32 a98;
    u32 a9c;
    u32 aa0;
    u32 aa4;
    s32 aa8;
    s32 aac;
    s32 ab0;
    s32 ab4;
    s32 ab8;
    s32 abc;
    s32 n : 4;
    u32 f4 : 1;
    u32 f5 : 1;
    u32 f6 : 1;
} S;

extern S gSndPlayers[];

void Rect_Union(s32 *result, s32 *firstRect, s32 *secondRect)
{
    s32 u, t;
    u = secondRect[0];
    t = firstRect[0];
    if (t > u) t = u;
    result[0] = t;
    u = secondRect[2];
    t = firstRect[2];
    if (t > u) t = u;
    result[2] = t;
    u = secondRect[1];
    t = firstRect[1];
    if (t < u) t = u;
    result[1] = t;
    u = secondRect[3];
    t = firstRect[3];
    if (t < u) t = u;
    result[3] = t;
}
