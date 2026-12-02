#include "world_map_state.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off





typedef struct {
    u8 pad[0xc];
    void (*yieldCallback)(s32);
} YieldCallbackAccess;

extern WorldMapState *(gWorldMap);
extern const s8 (gWorldMapAreaPointIndices[]);

extern s32 UiObj_Create(s32, s32, void *, s32);
extern void UiObj_ShowTree(s32);
extern void WorldMap_HandleAreaLabelMessage(void);
extern void WorldMap_BlendPalette(u16 *, u16 *, u16 *, u32, int);
extern void UiTexture_ReplacePaletteFromMemory(void *, u32, void *, u32);
extern void WorldMap_ReleaseListedEffects(void);

void WorldMap_EnterAreaView(YieldCallbackAccess *task, s32 animate, WorldMapPoint *nodePositions, s32 nodeIndex)
{
    s32 cursorAreaId;
    s32 pointIndex;
    WorldMapPoint *worldPoints;
    WorldMapPoint *selectedPoint;
    WorldMapAreaRect *areaRect;
    s32 startScrollX;
    s32 targetScrollX;
    s32 targetScrollY;
    s32 transitionWeight;
    s32 targetAreaTranslationX;
    s32 startScrollY;
    s32 targetAreaTranslationY;
    s32 startAreaTranslationX;
    s32 startAreaTranslationY;
    WorldMapEffectSlot *areaEffectSlot;
    s32 inverseWeight;
    s32 visualSlotIndex;

    gWorldMap->areaLabelWindow = UiObj_Create(0, 0x7c, WorldMap_HandleAreaLabelMessage, 0);
    UiObj_ShowTree(gWorldMap->areaLabelWindow);
    cursorAreaId = gWorldMap->cursorAreaId;
    areaRect = &gWorldMap->areaRects[cursorAreaId];
    worldPoints = (WorldMapPoint *)(gWorldMap->worldPointData + 8);
    pointIndex = gWorldMapAreaPointIndices[cursorAreaId];
    selectedPoint = &worldPoints[pointIndex];
    gWorldMap->zoomPivotX = (s32)((u32)worldPoints[pointIndex].x << 12);
    gWorldMap->zoomPivotY = (s32)((u32)selectedPoint->y << 12);
    gWorldMap->areaPivotDeltaX = (worldPoints[pointIndex].x - areaRect->x) * 2;
    gWorldMap->areaPivotDeltaY = (selectedPoint->y - areaRect->y) * 2;
    targetScrollX = (s32)((u32)(worldPoints[pointIndex].x - 0x80) << 12);
    targetScrollY = (s32)((u32)(selectedPoint->y - 0x4a) << 12);
    startScrollX = gWorldMap->scrollX;
    startScrollY = gWorldMap->scrollY;
    startAreaTranslationX = (s32)(((u32)(areaRect->x * 2 - worldPoints[pointIndex].x) << 12) - (u32)startScrollX);
    startAreaTranslationY = (s32)(((u32)(areaRect->y * 2 - selectedPoint->y) << 12) - (u32)startScrollY);
    targetAreaTranslationX = (s32)((0x80u - (u32)gWorldMap->areaPivotDeltaX) << 12);
    targetAreaTranslationY = (s32)((0x4au - (u32)gWorldMap->areaPivotDeltaY) << 12);
    areaEffectSlot = gWorldMap->areaEffectSlots[0];
    areaEffectSlot->positionX = (s32)((u32)nodePositions[nodeIndex].x << 12);
    areaEffectSlot->positionY = (s32)((u32)nodePositions[nodeIndex].y << 12);
    areaEffectSlot->depth = gWorldMap->nodeEntries[nodeIndex].depth;
    if (animate == 0) transitionWeight = 0x100; else transitionWeight = 0;
    gWorldMap->areaViewActive = 1;
    goto cond;
body:
    inverseWeight = 0x100 - transitionWeight;
    gWorldMap->scrollX = (targetScrollX * transitionWeight + startScrollX * inverseWeight) / 256;
    gWorldMap->scrollY = (targetScrollY * transitionWeight + startScrollY * inverseWeight) / 256;
    gWorldMap->areaTranslationX = (targetAreaTranslationX * transitionWeight + startAreaTranslationX * inverseWeight) / 256;
    gWorldMap->areaTranslationY = (targetAreaTranslationY * transitionWeight + startAreaTranslationY * inverseWeight) / 256;
    gWorldMap->areaTextureScale = 0.5f + 0.5f * (float)transitionWeight / 256.0f;
    gWorldMap->zoom = 1.0f + (float)transitionWeight / 256.0f;
    gWorldMap->areaViewOpacity = (transitionWeight * 31) / 256;
    gWorldMap->areaViewEffectSlot->spriteAlphaMultiplier = gWorldMap->areaViewOpacity;
    areaEffectSlot->scale = ((transitionWeight << 12) / 512) + 0x800;
    gWorldMap->markerEffectSlot->spriteAlphaMultiplier = 0x1f - (transitionWeight * 0x3e) / 256;
    if (gWorldMap->markerEffectSlot->spriteAlphaMultiplier < 0) gWorldMap->markerEffectSlot->spriteAlphaMultiplier = 0;
    gWorldMap->markerEffectSlot->scale = ((transitionWeight << 12) / 256) + 0x1000;
    gWorldMap->areaScalePivotX = (s32)((u32)gWorldMap->areaTranslationX + ((u32)gWorldMap->areaPivotDeltaX << 12));
    gWorldMap->areaScalePivotY = (s32)((u32)gWorldMap->areaTranslationY + ((u32)gWorldMap->areaPivotDeltaY << 12));
    gWorldMap->areaScale = areaEffectSlot->scale;
    visualSlotIndex = 0;
    goto jc;
jb:
    {
        WorldMapEffectSlot *transitionVisualSlot = gWorldMap->areaEffectSlots[visualSlotIndex];
        if (transitionVisualSlot != 0) {
            transitionVisualSlot->scale = areaEffectSlot->scale;
            transitionVisualSlot->spriteAlphaMultiplier = gWorldMap->areaViewOpacity;
        }
        transitionVisualSlot = gWorldMap->nodeStateEffectSlots[visualSlotIndex];
        if (transitionVisualSlot != 0) {
            transitionVisualSlot->scale = areaEffectSlot->scale;
            transitionVisualSlot->spriteAlphaMultiplier = gWorldMap->areaViewOpacity;
        }
    }
    visualSlotIndex++;
jc:
    if (visualSlotIndex < 0x10) goto jb;
    visualSlotIndex = 0;
    goto kc;
kb:
    {
        WorldMapEffectSlot *listedVisualSlot = gWorldMap->listedEffectSlots[visualSlotIndex];
        visualSlotIndex++;
        listedVisualSlot->spriteAlphaMultiplier = gWorldMap->markerEffectSlot->spriteAlphaMultiplier;
        listedVisualSlot->scale = gWorldMap->markerEffectSlot->scale;
    }
kc:
    if (visualSlotIndex < gWorldMap->listedEffectCount) goto kb;
    WorldMap_BlendPalette(gWorldMap->normalPaletteData, gWorldMap->locaPaletteData, gWorldMap->paletteBlendColors, transitionWeight, 0x40);
    WorldMap_BlendPalette(gWorldMap->selectPaletteData, gWorldMap->locaPaletteData, &gWorldMap->paletteBlendColors[0x20], transitionWeight, 0x40);
    WorldMap_BlendPalette(gWorldMap->worldBackPaletteData, gWorldMap->worldBack2PaletteData, &gWorldMap->paletteBlendColors[0x40], transitionWeight, 0x40);
    UiTexture_ReplacePaletteFromMemory(gWorldMap->worldGraTexture, gWorldMap->normalPaletteSlot, gWorldMap->paletteBlendColors, 0x40);
    UiTexture_ReplacePaletteFromMemory(gWorldMap->worldGraTexture, gWorldMap->selectedPaletteSlot, &gWorldMap->paletteBlendColors[0x20], 0x40);
    UiTexture_ReplacePaletteFromMemory(gWorldMap->mapUnderTexture, gWorldMap->mapUnderPaletteSlot, &gWorldMap->paletteBlendColors[0x40], 0x40);
    if (animate != 0) task->yieldCallback(1);
    transitionWeight += 8;
cond:
    if (transitionWeight <= 0x100) goto body;
    {
        s32 nodeByteOffset = (s32)((u32)nodeIndex * 0x30u);
        WorldMapState *state = gWorldMap;
        WorldMapNodeEntry *nodePosition = (WorldMapNodeEntry *)((u8 *)state->nodeEntries + nodeByteOffset);
        state->cursorEffectSlot->positionX = (s32)((u32)nodePosition->x << 12);
        state = gWorldMap;
        nodePosition = (WorldMapNodeEntry *)((u8 *)state->nodeEntries + nodeByteOffset);
        state->cursorEffectSlot->positionY = (s32)((u32)nodePosition->y << 12);
        gWorldMap->cursorEffectSlot->verticalOffset = 0;
        gWorldMap->cursorEffectSlot->transformMode = 1;
        gWorldMap->areaViewEffectSlot->spriteAlphaMultiplier = 0x1f;
        WorldMap_ReleaseListedEffects();
        gWorldMap->zoomPivotX = 0;
        gWorldMap->zoomPivotY = 0;
    }
}
