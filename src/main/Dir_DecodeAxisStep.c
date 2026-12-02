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

void Dir_DecodeAxisStep(u32 axisCode, s8 *stepXOut, s8 *stepYOut)
{
    *stepXOut = 0;
    *stepYOut = 0;
    switch (axisCode) {
    case 0:
        break;
    case 1:
        *stepXOut = -1;
        break;
    case 2:
        *stepXOut = 1;
        break;
    case 3:
        *stepYOut = -1;
        break;
    case 4:
        *stepYOut = 1;
        break;
    }
}
