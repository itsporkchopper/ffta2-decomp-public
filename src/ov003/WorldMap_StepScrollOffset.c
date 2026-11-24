#include "types.h"

typedef struct { u8 pad[0xec]; s32 scrollX; s32 scrollY; } G;
extern G *gWorldMap;

u32 WorldMap_StepScrollOffset(s32 targetX, s32 targetY)
{
    u32 reachedTarget = 1;
    if (gWorldMap->scrollX < targetX) {
        gWorldMap->scrollX += 0x2000;
        if (gWorldMap->scrollX >= targetX) {
            gWorldMap->scrollX = targetX;
        } else {
            reachedTarget = 0;
        }
    } else {
        gWorldMap->scrollX -= 0x2000;
        if (gWorldMap->scrollX <= targetX) {
            gWorldMap->scrollX = targetX;
        } else {
            reachedTarget = 0;
        }
    }
    if (gWorldMap->scrollY < targetY) {
        gWorldMap->scrollY += 0x2000;
        if (gWorldMap->scrollY >= targetY) {
            gWorldMap->scrollY = targetY;
        } else {
            reachedTarget = 0;
        }
    } else {
        gWorldMap->scrollY -= 0x2000;
        if (gWorldMap->scrollY <= targetY) {
            gWorldMap->scrollY = targetY;
        } else {
            reachedTarget = 0;
        }
    }
    return reachedTarget;
}
