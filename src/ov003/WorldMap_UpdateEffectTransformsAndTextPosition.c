#include "task.h"
#include "world_map_state.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off



extern WorldMapState *gWorldMap;
extern void EfxCommon_StartCachedInstanceSequenceFromByteId(s32, s32);
extern void EfxCommon_SetHandlePlaybackAndDrawingEnabled(s32, s32);
extern void MTX_Identity43_(void *);
extern void MTX_TransApply43(void *, void *, s32, s32, s32);
extern void MTX_ScaleApply43(void *, void *, s32, s32, s32);
extern s32 TextObject_GetLineWidth(s32);
extern void TextObject_SetIdArrayPosition(void *, s32, s32, s32);

void WorldMap_UpdateEffectTransformsAndTextPosition(TaskRecord *task)
{
    s32 slotIndex;
    WorldMapState *worldMap;
    WorldMapEffectSlot *slot;
    s32 x;
    s32 scrollX;
    s32 scrollY;
    s32 y;
    WorldMapState *zoomState;
    s32 pivotX;
    s32 pivotY;
    s32 pivotRelativeX;
    s32 pivotRelativeY;
    s32 negatedAreaTranslationX;
    s32 negatedAreaTranslationY;
    s32 textObjectId;

    worldMap = gWorldMap;
    if (worldMap == 0) return;
    if (worldMap->requestedMarkerSequence != worldMap->cachedMarkerSequence) {
        worldMap->cachedMarkerSequence = worldMap->requestedMarkerSequence;
        EfxCommon_StartCachedInstanceSequenceFromByteId(gWorldMap->markerEffectSlot->effectHandle, gWorldMap->requestedMarkerSequence);
    }
    slotIndex = 0;
    goto cond;
body:
    slot = &gWorldMap->effectSlots[slotIndex];
    if (slot->active == 0) goto next;
    EfxCommon_SetHandlePlaybackAndDrawingEnabled(slot->effectHandle, slot->playbackAndDrawingEnabled);
    MTX_Identity43_((u8 *)slot + 0x14);
    switch (slot->transformMode) {
    case 0: {
        zoomState = gWorldMap;
        pivotRelativeX = slot->positionX;
        y = slot->positionY;
        pivotX = zoomState->zoomPivotX;
        pivotY = zoomState->zoomPivotY;
        pivotRelativeX = pivotRelativeX - pivotX;
        y = y - pivotY;
        scrollX = zoomState->scrollX;
        scrollY = zoomState->scrollY;
        x = (s32)((float)pivotRelativeX * zoomState->zoom);
        y = (s32)((float)y * zoomState->zoom);
        x = x + pivotX - scrollX;
        y = y + pivotY - scrollY;
        break;
    }
    case 1: {
        WorldMapState *coordinateState = gWorldMap;
        negatedAreaTranslationX = -coordinateState->areaTranslationX;
        negatedAreaTranslationY = -coordinateState->areaTranslationY;
        pivotRelativeX = slot->positionX - negatedAreaTranslationX - coordinateState->areaScalePivotX;
        pivotRelativeY = slot->positionY - negatedAreaTranslationY - coordinateState->areaScalePivotY;
        x = coordinateState->areaScalePivotX + (pivotRelativeX * coordinateState->areaScale) / 4096;
        y = coordinateState->areaScalePivotY + (pivotRelativeY * coordinateState->areaScale) / 4096;
        break;
    }
    case 2:
        x = slot->positionX;
        y = slot->positionY;
        break;
    }
    MTX_TransApply43((u8 *)slot + 0x14, (u8 *)slot + 0x14, x / 100, -(y + slot->verticalOffset) / 100, -slot->depth);
    MTX_ScaleApply43((u8 *)slot + 0x14, (u8 *)slot + 0x14, slot->horizontalScaleMultiplier * slot->scale, slot->scale, 0x1000);
next:
    slotIndex++;
cond:
    if (slotIndex < 0x20) goto body;
    worldMap = gWorldMap;
    textObjectId = worldMap->areaLabelTextObjectId;
    if (textObjectId == -1) return;
    scrollX = worldMap->scrollX;
    x = worldMap->areaLabelX - scrollX / 4096;
    y = worldMap->areaLabelY - worldMap->scrollY / 4096;
    {
        u32 textWidth = (u32)TextObject_GetLineWidth(textObjectId);
        if ((s32)((u32)x - (textWidth >> 1)) < 5) {
            x = (textWidth >> 1) + 5;
        } else if ((s32)(x + (textWidth >> 1)) > 0xfb) {
            x = 0xfb - (textWidth >> 1);
        }
    }
    TextObject_SetIdArrayPosition(&gWorldMap->areaLabelTextObjectId, 1, (s16)x, (s16)y);
}
