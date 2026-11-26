#include "types.h"
extern u8 *gWorldMap;
extern void WorldMap_ClampScrollOffsetToCursorX(void);
void WorldMap_ClampScrollOffsetToCursor(void){ u8 *worldMap; s32 *scrollOffsetYPtr; s32 *cursorYPtr; s32 cursorY; s32 relativeY; WorldMap_ClampScrollOffsetToCursorX(); worldMap = gWorldMap; cursorYPtr = (s32 *)(*(u8 **)(worldMap + 0x1bc) + 8); scrollOffsetYPtr = (s32 *)(worldMap + 0xf0); relativeY = *scrollOffsetYPtr; cursorY = *cursorYPtr; relativeY = cursorY - relativeY;
    if (relativeY < 0x30000) {
        *scrollOffsetYPtr = cursorY - 0x30000;
        return;
    }
    if (relativeY > 0x64000) {
        *scrollOffsetYPtr = cursorY - 0x64000;
    }
}
