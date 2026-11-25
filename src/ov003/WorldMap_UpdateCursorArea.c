#include "types.h"
typedef struct { u8 pad[0x1bc]; } St;
extern u8 *gWorldMap;
extern s16 WorldMap_GetAreaAt(s32 x, s32 y);
void WorldMap_UpdateCursorArea(void) {
    s32 *o = *(s32 **)(gWorldMap + 0x1bc);
    s32 x = o[1];
    s32 y = o[2];
    *(s16 *)(gWorldMap + 0x100) = WorldMap_GetAreaAt(x / 4096, y / 4096);
    *(s16 *)(gWorldMap + 0x102) = *(s16 *)(gWorldMap + 0x100);
}
