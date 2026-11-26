#include "types.h"
typedef struct { u8 pad0[4]; s32 x; s32 y; } WorldMapCursorPositionAccess;
typedef struct {
    u8 pad0[0xec]; s32 scrollOffsetX; s32 scrollOffsetY;
    u8 pad1[0x1bc - 0xf4]; WorldMapCursorPositionAccess *cursor;
    u8 pad2[0x8474 - 0x1c0]; s8 sel[0x400];
    u8 pad3[0x8874 - 0x8874]; s32 areaSelectionCount; s32 areaSelectionIndex;
} WorldMapCursorInputAccess;
extern WorldMapCursorInputAccess *gWorldMap;
extern void WorldMap_MoveCursorToArea(s32 a);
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
            WorldMap_MoveCursorToArea(gWorldMap->sel[gWorldMap->areaSelectionIndex]);
            WorldMap_PlaySound(6);
        } else if (cycleKeys & 0x200) {
            gWorldMap->areaSelectionIndex--;
            if (gWorldMap->areaSelectionIndex < 0) {
                gWorldMap->areaSelectionIndex = gWorldMap->areaSelectionCount - 1;
            }
            WorldMap_MoveCursorToArea(gWorldMap->sel[gWorldMap->areaSelectionIndex]);
            WorldMap_PlaySound(6);
        }
        return;
    }
    if (firstAreaInputBits & 2) {
        WorldMap_MoveCursorToArea(gWorldMap->sel[0]);
        WorldMap_PlaySound(6);
        gWorldMap->areaSelectionIndex = 0;
        return;
    }
    if (directionKeys & 0x40) {
        WorldMapCursorPositionAccess *cursor = gWorldMap->cursor;
        s32 relativeY = cursor->y - gWorldMap->scrollOffsetY;
        if (relativeY > 0x8000) {
            cursor->y -= 0x3000;
        }
    } else if (directionKeys & 0x80) {
        WorldMapCursorPositionAccess *cursor = gWorldMap->cursor;
        s32 relativeY = cursor->y - gWorldMap->scrollOffsetY;
        if (relativeY < 0xb8000) {
            cursor->y += 0x3000;
        }
    }
    if (directionKeys & 0x10) {
        WorldMapCursorPositionAccess *cursor = gWorldMap->cursor;
        s32 relativeX = cursor->x - gWorldMap->scrollOffsetX;
        if (relativeX < 0xf8000) {
            cursor->x += 0x3000;
        }
    } else if (directionKeys & 0x20) {
        WorldMapCursorPositionAccess *cursor = gWorldMap->cursor;
        s32 relativeX = cursor->x - gWorldMap->scrollOffsetX;
        if (relativeX > 0x8000) {
            cursor->x -= 0x3000;
        }
    }
}
