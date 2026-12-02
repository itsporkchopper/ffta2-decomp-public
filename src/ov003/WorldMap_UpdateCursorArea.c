#include "world_map_state.h"
typedef struct { u8 pad[0x1bc]; } St;
extern WorldMapState *gWorldMap;
extern s16 WorldMap_GetAreaAt(s32 x, s32 y);
void WorldMap_UpdateCursorArea(void) {
    s32 *cursorSlotWords = ((s32 *)gWorldMap->cursorEffectSlot);
    s32 x = cursorSlotWords[1];
    s32 y = cursorSlotWords[2];
    gWorldMap->cursorAreaId = WorldMap_GetAreaAt(x / 4096, y / 4096);
    gWorldMap->viewAreaId = gWorldMap->cursorAreaId;
}
