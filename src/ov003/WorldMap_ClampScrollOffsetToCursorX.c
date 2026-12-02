#include "world_map_state.h"
extern WorldMapState *gWorldMap;
void WorldMap_ClampScrollOffsetToCursorX(void){ WorldMapState *worldMap; s32 *scrollXPointer; s32 *cursorXPointer; s32 cursorX; s32 d; worldMap = gWorldMap; cursorXPointer = (s32 *)&worldMap->cursorEffectSlot->positionX; scrollXPointer = (s32 *)(&worldMap->scrollX); d = *scrollXPointer; cursorX = *cursorXPointer; d = cursorX - d;
    if (d < 0x40000) {
        *scrollXPointer = cursorX - 0x40000;
        return;
    }
    if (d > 0xc0000) {
        *scrollXPointer = cursorX - 0xc0000;
    }
}
