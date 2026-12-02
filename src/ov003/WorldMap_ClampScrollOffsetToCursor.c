#include "world_map_state.h"
extern WorldMapState *gWorldMap;
extern void WorldMap_ClampScrollOffsetToCursorX(void);
void WorldMap_ClampScrollOffsetToCursor(void){ WorldMapState *worldMap; s32 *scrollOffsetYPtr; s32 *cursorYPtr; s32 cursorY; s32 relativeY; WorldMap_ClampScrollOffsetToCursorX(); worldMap = gWorldMap; cursorYPtr = (s32 *)&worldMap->cursorEffectSlot->positionY; scrollOffsetYPtr = (s32 *)(&worldMap->scrollY); relativeY = *scrollOffsetYPtr; cursorY = *cursorYPtr; relativeY = cursorY - relativeY;
    if (relativeY < 0x30000) {
        *scrollOffsetYPtr = cursorY - 0x30000;
        return;
    }
    if (relativeY > 0x64000) {
        *scrollOffsetYPtr = cursorY - 0x64000;
    }
}
