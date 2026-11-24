#include "types.h"

typedef struct { u8 pad[0xec]; s32 ex; s32 ey; } G;
extern G *gWorldMap;

u32 WorldMap_StepScrollOffset(s32 a, s32 b)
{
    u32 r = 1;
    if (gWorldMap->ex < a) {
        gWorldMap->ex += 0x2000;
        if (gWorldMap->ex >= a) {
            gWorldMap->ex = a;
        } else {
            r = 0;
        }
    } else {
        gWorldMap->ex -= 0x2000;
        if (gWorldMap->ex <= a) {
            gWorldMap->ex = a;
        } else {
            r = 0;
        }
    }
    if (gWorldMap->ey < b) {
        gWorldMap->ey += 0x2000;
        if (gWorldMap->ey >= b) {
            gWorldMap->ey = b;
        } else {
            r = 0;
        }
    } else {
        gWorldMap->ey -= 0x2000;
        if (gWorldMap->ey <= b) {
            gWorldMap->ey = b;
        } else {
            r = 0;
        }
    }
    return r;
}
