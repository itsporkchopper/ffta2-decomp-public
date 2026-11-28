#include "types.h"

typedef struct { s16 x, y; } WorldMapPointAccess;
typedef struct { u8 pad[0x44]; s32 scale; s32 depth; s32 spriteAlphaMultiplier; } WorldMapEffectTransformAccess;
typedef struct { s16 x, y; s32 pad; } AreaElementRectAccess;

typedef struct {
    u16 paletteBlendColors[96];
    u16 *selectPaletteData;
    u16 *normalPaletteData;
    u16 *locaPaletteData;
    u16 *worldBackPaletteData;
    u16 *worldBack2PaletteData;
    u32 padd4;
    u8 *worldPointData;
    u8 pad_dc[0xec - 0xdc];
    s32 scrollX;
    s32 scrollY;
    u8 pad_f4[0xfc - 0xf4];
    u8 selectedPaletteSlot;
    u8 normalPaletteSlot;
    u8 bfe;
    u8 mapUnderPaletteSlot;
    s16 cursorAreaId;
    s16 viewAreaId;
    u8 pad_104[0x110 - 0x104];
    float zoom;
    float areaTextureScale;
    s32 areaTranslationX;
    s32 areaTranslationY;
    s32 areaPivotDeltaX;
    s32 areaPivotDeltaY;
    s32 zoomPivotX;
    s32 zoomPivotY;
    s32 areaScalePivotX;
    s32 areaScalePivotY;
    s32 areaScale;
    u8 pad_13c[0x178 - 0x13c];
    void *worldGraTexture;
    u8 pad_17c[0x184 - 0x17c];
    void *mapUnderTexture;
    u8 pad_188[0x1c0 - 0x188];
    WorldMapEffectTransformAccess *markerEffectSlot;
    WorldMapEffectTransformAccess *areaVisualSlots[16];
    WorldMapEffectTransformAccess *nodeStateEffectSlots[16];
    u32 pad244[4];
    WorldMapEffectTransformAccess *listedVisualSlots[32];
    s32 listedEffectCount;
} WorldMapExitAreaAccess;

typedef struct {
    u8 pad[0x378];
    s32 areaViewOpacity;
    u8 pad_37c[0x398 - 0x37c];
    s32 areaEfxChoice;
    s32 areaViewActive;
    AreaElementRectAccess areaElementRectsPrefix[1];
    u8 pad_3a8[0x87c - 0x3a8];
    void *effectSlot;
} WorldMapExitAreaBiasedAccess;

#define H8(g) ((WorldMapExitAreaBiasedAccess *)((u8 *)(g) + 0x8000))

typedef struct {
    u8 pad[0xc];
    void (*yieldCallback)(s32);
} YieldCallbackAccess;

extern WorldMapExitAreaAccess *gWorldMap;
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
    WorldMapPointAccess *selectedPoint;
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
    selectedPoint = &((WorldMapPointAccess *)sx)[pointIndex];
    gWorldMap->zoomPivotX = ((WorldMapPointAccess *)sx)[pointIndex].x << 12;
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
    H8(gWorldMap)->areaViewOpacity = (idx * 31) / 256;
    gWorldMap->areaScale = ((idx << 12) / 512) + 0x800;
    gWorldMap->areaScalePivotX = gWorldMap->areaTranslationX + (gWorldMap->areaPivotDeltaX << 12);
    gWorldMap->areaScalePivotY = gWorldMap->areaTranslationY + (gWorldMap->areaPivotDeltaY << 12);
    gWorldMap->markerEffectSlot->spriteAlphaMultiplier = (i * 31) / 256;
    gWorldMap->markerEffectSlot->scale = ((idx << 12) / 256) + 0x1000;
    ((WorldMapEffectTransformAccess *)H8(gWorldMap)->effectSlot)->spriteAlphaMultiplier = H8(gWorldMap)->areaViewOpacity;
    j = 0;
    goto jc;
jb:
    {
        WorldMapEffectTransformAccess *transitionVisualSlot = gWorldMap->areaVisualSlots[j];
        if (transitionVisualSlot != 0) {
            transitionVisualSlot->scale = gWorldMap->areaScale;
            transitionVisualSlot->spriteAlphaMultiplier = H8(gWorldMap)->areaViewOpacity;
        }
        transitionVisualSlot = gWorldMap->nodeStateEffectSlots[j];
        if (transitionVisualSlot != 0) {
            transitionVisualSlot->scale = gWorldMap->areaScale;
            transitionVisualSlot->spriteAlphaMultiplier = H8(gWorldMap)->areaViewOpacity;
        }
    }
    j++;
jc:
    if (j < 0x10) goto jb;
    j = 0;
    goto kc;
kb:
    {
        WorldMapEffectTransformAccess *listedVisualSlot = gWorldMap->listedVisualSlots[j];
        j++;
        listedVisualSlot->spriteAlphaMultiplier = gWorldMap->markerEffectSlot->spriteAlphaMultiplier;
        listedVisualSlot->scale = gWorldMap->markerEffectSlot->scale;
    }
kc:
    if (j < gWorldMap->listedEffectCount) goto kb;
    WorldMap_BlendPalette(gWorldMap->locaPaletteData, gWorldMap->normalPaletteData, (u16 *)gWorldMap, i, 0x40);
    WorldMap_BlendPalette(gWorldMap->locaPaletteData, gWorldMap->selectPaletteData, (u16 *)gWorldMap + 0x20, i, 0x40);
    WorldMap_BlendPalette(gWorldMap->worldBack2PaletteData, gWorldMap->worldBackPaletteData, (u16 *)gWorldMap + 0x40, i, 0x40);
    UiTexture_ReplacePaletteFromMemory(gWorldMap->worldGraTexture, gWorldMap->normalPaletteSlot, gWorldMap, 0x40);
    UiTexture_ReplacePaletteFromMemory(gWorldMap->worldGraTexture, gWorldMap->selectedPaletteSlot, (u16 *)gWorldMap + 0x20, 0x40);
    UiTexture_ReplacePaletteFromMemory(gWorldMap->mapUnderTexture, gWorldMap->mapUnderPaletteSlot, (u16 *)gWorldMap + 0x40, 0x40);
    WorldMap_StepScrollOffset(sx, targetScrollY);
    {
        AreaElementRectAccess *previousAreaRect = (AreaElementRectAccess *)((u8 *)gWorldMap + 0x83a0) + previousAreaId;
        gWorldMap->areaTranslationX = (((previousAreaRect->x * 2 - selectedPoint->x) << 12) - gWorldMap->scrollX);
        gWorldMap->areaTranslationY = (((previousAreaRect->y * 2 - selectedPoint->y) << 12) - gWorldMap->scrollY);
    }
    task->yieldCallback(1);
    i += 8;
cond:
    if (i <= 0x100) goto body;
    ((WorldMapEffectTransformAccess *)H8(gWorldMap)->effectSlot)->spriteAlphaMultiplier = 0;
    H8(gWorldMap)->areaEfxChoice = -1;
    H8(gWorldMap)->areaViewActive = 0;
    WorldMap_ReleaseEffectSlot(H8(gWorldMap)->effectSlot);
    H8(gWorldMap)->effectSlot = 0;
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
