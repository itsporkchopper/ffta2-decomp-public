#include "world_map_state.h"





typedef struct {
    u8 pad[0xc];
    void (*yieldCallback)(s32);
} YieldCallbackAccess;

extern WorldMapState *gWorldMap;
extern const s8 gWorldMapAreaPointIndices[];

extern s32 SaveData_GetByteVariable(s32);
extern void WorldMap_ResetCursorToArea(s32, s32);
extern void WorldMap_ClampScrollOffsetToCursor(void);
extern void WorldMap_ClampScrollOffset(void);
extern void WorldMap_ReleaseListedEffects(void);
extern void WorldMap_CreateEffectList(void);
extern void WorldMap_BlendPalette(u16 *, u16 *, u16 *, u32, int);
extern void UiTexture_ReplacePaletteFromMemory(void *, u32, void *, u32);
extern u32 WorldMap_StepScrollOffset(s32, s32);
extern void WorldMap_ReleaseEffectSlot(void *);
extern void WorldMap_UnloadArea(void);

#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
void WorldMap_ExitAreaView(YieldCallbackAccess *task, s32 idx)
{
    s32 previousAreaId = gWorldMap->cursorAreaId;
    WorldMapPoint *selectedPoint;
    s32 i;
    s32 sx;
    s32 targetScrollY;
    s32 pointIndex;
    s32 j;
    s32 startScrollX;

    sx = (s32)(gWorldMap->worldPointData + 8);
    startScrollX = gWorldMap->scrollX;
    pointIndex = gWorldMapAreaPointIndices[previousAreaId];
    i = gWorldMap->scrollY;
    selectedPoint = &((WorldMapPoint *)sx)[pointIndex];
    gWorldMap->zoomPivotX = ((WorldMapPoint *)sx)[pointIndex].x << 12;
    gWorldMap->zoomPivotY = selectedPoint->y << 12;
    WorldMap_ResetCursorToArea(SaveData_GetByteVariable(0x16), idx);
    WorldMap_ClampScrollOffsetToCursor();
    WorldMap_ClampScrollOffset();
    sx = gWorldMap->scrollX;
    targetScrollY = gWorldMap->scrollY;
    gWorldMap->scrollX = startScrollX;
    gWorldMap->scrollY = i;
    gWorldMap->cursorAreaId = idx;
    WorldMap_ReleaseListedEffects();
    WorldMap_CreateEffectList();
    i = 0;
    goto cond;
body:
    idx = 0x100 - i;
    gWorldMap->areaTextureScale = 0.5f + 0.5f * (float)idx / 256.0f;
    gWorldMap->zoom = 1.0f + (float)idx / 256.0f;
    gWorldMap->areaViewOpacity = (idx * 31) / 256;
    gWorldMap->areaScale = ((idx << 12) / 512) + 0x800;
    gWorldMap->areaScalePivotX = gWorldMap->areaTranslationX + (gWorldMap->areaPivotDeltaX << 12);
    gWorldMap->areaScalePivotY = gWorldMap->areaTranslationY + (gWorldMap->areaPivotDeltaY << 12);
    gWorldMap->markerEffectSlot->spriteAlphaMultiplier = (i * 31) / 256;
    gWorldMap->markerEffectSlot->scale = ((idx << 12) / 256) + 0x1000;
    gWorldMap->areaViewEffectSlot->spriteAlphaMultiplier = gWorldMap->areaViewOpacity;
    j = 0;
    goto jc;
jb:
    {
        WorldMapEffectSlot *transitionVisualSlot = gWorldMap->areaEffectSlots[j];
        if (transitionVisualSlot != 0) {
            transitionVisualSlot->scale = gWorldMap->areaScale;
            transitionVisualSlot->spriteAlphaMultiplier = gWorldMap->areaViewOpacity;
        }
        transitionVisualSlot = gWorldMap->nodeStateEffectSlots[j];
        if (transitionVisualSlot != 0) {
            transitionVisualSlot->scale = gWorldMap->areaScale;
            transitionVisualSlot->spriteAlphaMultiplier = gWorldMap->areaViewOpacity;
        }
    }
    j++;
jc:
    if (j < 0x10) goto jb;
    j = 0;
    goto kc;
kb:
    {
        WorldMapEffectSlot *listedVisualSlot = gWorldMap->listedEffectSlots[j];
        j++;
        listedVisualSlot->spriteAlphaMultiplier = gWorldMap->markerEffectSlot->spriteAlphaMultiplier;
        listedVisualSlot->scale = gWorldMap->markerEffectSlot->scale;
    }
kc:
    if (j < gWorldMap->listedEffectCount) goto kb;
    WorldMap_BlendPalette(gWorldMap->locaPaletteData, gWorldMap->normalPaletteData, gWorldMap->paletteBlendColors, i, 0x40);
    WorldMap_BlendPalette(gWorldMap->locaPaletteData, gWorldMap->selectPaletteData, &gWorldMap->paletteBlendColors[0x20], i, 0x40);
    WorldMap_BlendPalette(gWorldMap->worldBack2PaletteData, gWorldMap->worldBackPaletteData, &gWorldMap->paletteBlendColors[0x40], i, 0x40);
    UiTexture_ReplacePaletteFromMemory(gWorldMap->worldGraTexture, gWorldMap->normalPaletteSlot, gWorldMap->paletteBlendColors, 0x40);
    UiTexture_ReplacePaletteFromMemory(gWorldMap->worldGraTexture, gWorldMap->selectedPaletteSlot, &gWorldMap->paletteBlendColors[0x20], 0x40);
    UiTexture_ReplacePaletteFromMemory(gWorldMap->mapUnderTexture, gWorldMap->mapUnderPaletteSlot, &gWorldMap->paletteBlendColors[0x40], 0x40);
    WorldMap_StepScrollOffset(sx, targetScrollY);
    {
        WorldMapAreaRect *previousAreaRect = &gWorldMap->areaRects[previousAreaId];
        gWorldMap->areaTranslationX = (((previousAreaRect->x * 2 - selectedPoint->x) << 12) - gWorldMap->scrollX);
        gWorldMap->areaTranslationY = (((previousAreaRect->y * 2 - selectedPoint->y) << 12) - gWorldMap->scrollY);
    }
    task->yieldCallback(1);
    i += 8;
cond:
    if (i <= 0x100) goto body;
    gWorldMap->areaViewEffectSlot->spriteAlphaMultiplier = 0;
    gWorldMap->areaEfxChoice = -1;
    gWorldMap->areaViewActive = 0;
    WorldMap_ReleaseEffectSlot(gWorldMap->areaViewEffectSlot);
    gWorldMap->areaViewEffectSlot = 0;
    j = 1;
wl:
    if (WorldMap_StepScrollOffset(sx, targetScrollY) != 1) {
        task->yieldCallback(j);
        goto wl;
    }
    gWorldMap->viewAreaId = gWorldMap->cursorAreaId;
    gWorldMap->zoomPivotX = 0;
    gWorldMap->zoomPivotY = 0;
    WorldMap_UnloadArea();
}
