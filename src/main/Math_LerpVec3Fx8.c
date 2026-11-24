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

void Math_LerpVec3Fx8(s32 *result, s32 *start, s32 *end, s32 weightFx8)
{
    result[0] = start[0] + ((weightFx8 * (end[0] - start[0])) >> 8);
    result[1] = start[1] + ((weightFx8 * (end[1] - start[1])) >> 8);
    result[2] = start[2] + ((weightFx8 * (end[2] - start[2])) >> 8);
}
