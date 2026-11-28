#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off

typedef struct WorldMapEffectTransformUpdateSlotView {
    s16 active;
    s16 transformMode;
    s32 positionX, positionY, verticalOffset, effectHandle;
    u8 pad14[0x44 - 0x14];
    s32 scale, depth, spriteAlphaMultiplier, playbackAndDrawingEnabled, horizontalScaleMultiplier;
} WorldMapEffectTransformUpdateSlotView;

typedef struct WorldMapEffectTransformUpdateStateView {
    u8 pad0[0xec];
    s32 scrollX, scrollY;
    u8 pad1[0x110 - 0xf4];
    float zoom;
    s32 f114;
    s32 areaTranslationX, areaTranslationY;
    u8 pad2[0x128 - 0x120];
    s32 zoomPivotX, zoomPivotY, areaScalePivotX, areaScalePivotY, areaScaleFx12;
    u8 pad3[0x1c0 - 0x13c];
    struct { u8 pad[0x10]; s32 effectHandle; } *markerEffectSlot;
    u8 pad4[0x2d8 - 0x1c4];
    s32 requestedMarkerSequence, cachedMarkerSequence;
    WorldMapEffectTransformUpdateSlotView effectSlots[32];
    u8 pad5[0x837c - 0x2e0 - 32 * 0x58];
    s16 textObjectId;
    u8 pad837e[2];
    s32 textX, textY;
} WorldMapEffectTransformUpdateStateView;

extern WorldMapEffectTransformUpdateStateView *gWorldMap;
extern void EfxCommon_StartCachedInstanceSequenceFromByteId(s32, s32);
extern void EfxCommon_SetHandlePlaybackAndDrawingEnabled(s32, s32);
extern void MTX_Identity43_(void *);
extern void MTX_TransApply43(void *, void *, s32, s32, s32);
extern void MTX_ScaleApply43(void *, void *, s32, s32, s32);
extern s32 TextObject_GetLineWidth(s32);
extern void TextObject_SetIdArrayPosition(void *, s32, s32, s32);

void WorldMap_UpdateEffectTransformsAndTextPosition(void)
{
    s32 slotIndex;
    WorldMapEffectTransformUpdateStateView *worldMap;
    WorldMapEffectTransformUpdateSlotView *slot;
    s32 x;
    s32 scrollX;
    s32 scrollY;
    s32 y;
    WorldMapEffectTransformUpdateStateView *zoomState;
    s32 pivotX;
    s32 pivotY;
    s32 sx;
    s32 sy;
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
    slot = (WorldMapEffectTransformUpdateSlotView *)((u8 *)gWorldMap + 0x2e0 + slotIndex * 0x58);
    if (slot->active == 0) goto next;
    EfxCommon_SetHandlePlaybackAndDrawingEnabled(slot->effectHandle, slot->playbackAndDrawingEnabled);
    MTX_Identity43_((u8 *)slot + 0x14);
    switch (slot->transformMode) {
    case 0: {
        zoomState = gWorldMap;
        sx = slot->positionX;
        y = slot->positionY;
        pivotX = zoomState->zoomPivotX;
        pivotY = zoomState->zoomPivotY;
        sx = sx - pivotX;
        y = y - pivotY;
        scrollX = zoomState->scrollX;
        scrollY = zoomState->scrollY;
        x = (s32)((float)sx * zoomState->zoom);
        y = (s32)((float)y * zoomState->zoom);
        x = x + pivotX - scrollX;
        y = y + pivotY - scrollY;
        break;
    }
    case 1: {
        WorldMapEffectTransformUpdateStateView *coordinateState = gWorldMap;
        negatedAreaTranslationX = -coordinateState->areaTranslationX;
        negatedAreaTranslationY = -coordinateState->areaTranslationY;
        sx = slot->positionX - negatedAreaTranslationX - coordinateState->areaScalePivotX;
        sy = slot->positionY - negatedAreaTranslationY - coordinateState->areaScalePivotY;
        x = coordinateState->areaScalePivotX + (sx * coordinateState->areaScaleFx12) / 4096;
        y = coordinateState->areaScalePivotY + (sy * coordinateState->areaScaleFx12) / 4096;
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
    textObjectId = worldMap->textObjectId;
    if (textObjectId == -1) return;
    scrollX = worldMap->scrollX;
    x = worldMap->textX - scrollX / 4096;
    y = worldMap->textY - worldMap->scrollY / 4096;
    {
        u32 textWidth = (u32)TextObject_GetLineWidth(textObjectId);
        if ((s32)((u32)x - (textWidth >> 1)) < 5) {
            x = (textWidth >> 1) + 5;
        } else if ((s32)(x + (textWidth >> 1)) > 0xfb) {
            x = 0xfb - (textWidth >> 1);
        }
    }
    TextObject_SetIdArrayPosition(&gWorldMap->textObjectId, 1, (s16)x, (s16)y);
}
