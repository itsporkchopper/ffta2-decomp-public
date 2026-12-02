#include "world_map_state.h"
extern WorldMapState *gWorldMap;
extern void WorldMap_MoveCursorToArea(s32 areaIndex);
extern void WorldMap_PlaySound(u32 a);
void WorldMap_HandleCursorInput(u32 directionKeys, u32 cycleKeys, u32 firstAreaInputBits)
{
    if (cycleKeys & 0x300) {
        if (gWorldMap->areaSelectionCount == 0) {
            return;
        }
        if (cycleKeys & 0x100) {
            gWorldMap->areaSelectionIndex++;
            if (gWorldMap->areaSelectionIndex > gWorldMap->areaSelectionCount - 1) {
                gWorldMap->areaSelectionIndex = 0;
            }
            WorldMap_MoveCursorToArea(gWorldMap->areaSelectionList[gWorldMap->areaSelectionIndex]);
            WorldMap_PlaySound(6);
        } else if (cycleKeys & 0x200) {
            gWorldMap->areaSelectionIndex--;
            if (gWorldMap->areaSelectionIndex < 0) {
                gWorldMap->areaSelectionIndex = gWorldMap->areaSelectionCount - 1;
            }
            WorldMap_MoveCursorToArea(gWorldMap->areaSelectionList[gWorldMap->areaSelectionIndex]);
            WorldMap_PlaySound(6);
        }
        return;
    }
    if (firstAreaInputBits & 2) {
        WorldMap_MoveCursorToArea(gWorldMap->areaSelectionList[0]);
        WorldMap_PlaySound(6);
        gWorldMap->areaSelectionIndex = 0;
        return;
    }
    if (directionKeys & 0x40) {
        WorldMapEffectSlot *cursor = gWorldMap->cursorEffectSlot;
        s32 relativeY = cursor->positionY - gWorldMap->scrollY;
        if (relativeY > 0x8000) {
            cursor->positionY -= 0x3000;
        }
    } else if (directionKeys & 0x80) {
        WorldMapEffectSlot *cursor = gWorldMap->cursorEffectSlot;
        s32 relativeY = cursor->positionY - gWorldMap->scrollY;
        if (relativeY < 0xb8000) {
            cursor->positionY += 0x3000;
        }
    }
    if (directionKeys & 0x10) {
        WorldMapEffectSlot *cursor = gWorldMap->cursorEffectSlot;
        s32 relativeX = cursor->positionX - gWorldMap->scrollX;
        if (relativeX < 0xf8000) {
            cursor->positionX += 0x3000;
        }
    } else if (directionKeys & 0x20) {
        WorldMapEffectSlot *cursor = gWorldMap->cursorEffectSlot;
        s32 relativeX = cursor->positionX - gWorldMap->scrollX;
        if (relativeX > 0x8000) {
            cursor->positionX -= 0x3000;
        }
    }
}
