#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off

typedef struct { s16 x, y; } WorldMapPointAccess;
typedef struct { u16 a; u16 transformMode; s32 positionX; s32 positionY; s32 verticalOffset; u8 pad[0x44 - 0x10]; s32 scale; s32 depth; s32 f4c; } WorldMapEffectTransformAccess;
typedef struct { s16 x, y; s32 pad; } AreaElementRectAccess;
typedef struct { u8 pad[0x24]; s32 depth; u8 pad28[0x30 - 0x28]; } AreaNodeDepthAccess;
typedef struct { u8 pad[0x4]; s32 cursorX; s32 cursorY; u8 pad2[0x30 - 0xc]; } AreaNodePositionAccess;

typedef struct {
    u16 pal[96];
    u16 *c0;
    u16 *c4;
    u16 *c8;
    u16 *cc;
    u16 *d0;
    u32 padd4;
    u8 *d8;
    u8 pad_dc[0xec - 0xdc];
    s32 scrollX;
    s32 scrollY;
    u8 pad_f4[0xfc - 0xf4];
    u8 bfc;
    u8 bfd;
    u8 bfe;
    u8 bff;
    s16 cursorAreaId;
    s16 viewAreaId;
    u8 pad_104[0x110 - 0x104];
    float zoom;
    float f114;
    s32 areaTranslationX;
    s32 areaTranslationY;
    s32 areaPivotDeltaX;
    s32 areaPivotDeltaY;
    s32 zoomPivotX;
    s32 zoomPivotY;
    s32 areaScalePivotX;
    s32 areaScalePivotY;
    s32 areaScale;
    u8 pad_13c[0x160 - 0x13c];
    s32 areaLabelWindow;
    u8 pad_164[0x178 - 0x164];
    void *f178;
    u8 pad_17c[0x184 - 0x17c];
    void *f184;
    u8 pad_188[0x1bc - 0x188];
    WorldMapEffectTransformAccess *cursorEffectSlot;
    WorldMapEffectTransformAccess *markerEffectSlot;
    WorldMapEffectTransformAccess *a1c4[16];
    WorldMapEffectTransformAccess *a204[16];
    u32 pad244[4];
    WorldMapEffectTransformAccess *a254[32];
    s32 listedEffectCount;
} WorldMapEnterAreaAccess;

typedef struct {
    u8 pad[0x360];
    AreaNodeDepthAccess *f360;
    u8 pad_364[0x378 - 0x364];
    s32 f378;
    u8 pad_37c[0x398 - 0x37c];
    s32 f398;
    s32 f39c;
    AreaElementRectAccess t3a0[1];
    u8 pad_3a8[0x87c - 0x3a8];
    void *effectSlot;
} H;

#define H8(g) ((H *)((u8 *)(g) + 0x8000))

typedef struct {
    u8 pad[0xc];
    void (*yieldCallback)(s32);
} YieldCallbackAccess;

extern WorldMapEnterAreaAccess *(gWorldMap);
extern const s8 (gWorldMapAreaPointIndices[]);

extern s32 UiObj_Create(s32, s32, void *, s32);
extern void UiObj_ShowTree(s32);
extern void WorldMap_HandleAreaLabelMessage(void);
extern void WorldMap_BlendPalette(u16 *, u16 *, u16 *, u32, int);
extern void UiTexture_ReplacePaletteFromMemory(void *, u32, void *, u32);
extern void WorldMap_ReleaseListedEffects(void);

void WorldMap_EnterAreaView(YieldCallbackAccess *self, s32 animate, WorldMapPointAccess *positions, s32 nodeIndex)
{
    s32 cursorAreaId;
    s32 pointIndex;
    WorldMapPointAccess *worldPoints;
    WorldMapPointAccess *selectedPoint;
    AreaElementRectAccess *b;
    AreaElementRectAccess *areaRect;
    s32 startScrollX;
    s32 targetScrollX;
    s32 targetScrollY;
    s32 i;
    s32 targetAreaTranslationX;
    s32 startScrollY;
    s32 targetAreaTranslationY;
    s32 startAreaTranslationX;
    s32 startAreaTranslationY;
    WorldMapEffectTransformAccess *areaEffectSlot;
    s32 inverseWeight;
    s32 j;

    gWorldMap->areaLabelWindow = UiObj_Create(0, 0x7c, WorldMap_HandleAreaLabelMessage, 0);
    UiObj_ShowTree(gWorldMap->areaLabelWindow);
    cursorAreaId = gWorldMap->cursorAreaId;
    b = (AreaElementRectAccess *)((u8 *)gWorldMap + 0x3a0);
    areaRect = (AreaElementRectAccess *)((u8 *)b + 0x8000) + cursorAreaId;
    worldPoints = (WorldMapPointAccess *)(gWorldMap->d8 + 8);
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
    areaEffectSlot = gWorldMap->a1c4[0];
    areaEffectSlot->positionX = (s32)((u32)positions[nodeIndex].x << 12);
    areaEffectSlot->positionY = (s32)((u32)positions[nodeIndex].y << 12);
    areaEffectSlot->depth = H8(gWorldMap)->f360[nodeIndex].depth;
    if (animate == 0) i = 0x100; else i = 0;
    H8(gWorldMap)->f39c = 1;
    goto cond;
body:
    inverseWeight = 0x100 - i;
    gWorldMap->scrollX = (targetScrollX * i + startScrollX * inverseWeight) / 256;
    gWorldMap->scrollY = (targetScrollY * i + startScrollY * inverseWeight) / 256;
    gWorldMap->areaTranslationX = (targetAreaTranslationX * i + startAreaTranslationX * inverseWeight) / 256;
    gWorldMap->areaTranslationY = (targetAreaTranslationY * i + startAreaTranslationY * inverseWeight) / 256;
    gWorldMap->f114 = 0.5f + 0.5f * (float)i / 256.0f;
    gWorldMap->zoom = 1.0f + (float)i / 256.0f;
    H8(gWorldMap)->f378 = (i * 31) / 256;
    ((WorldMapEffectTransformAccess *)H8(gWorldMap)->effectSlot)->f4c = H8(gWorldMap)->f378;
    areaEffectSlot->scale = ((i << 12) / 512) + 0x800;
    gWorldMap->markerEffectSlot->f4c = 0x1f - (i * 0x3e) / 256;
    if (gWorldMap->markerEffectSlot->f4c < 0) gWorldMap->markerEffectSlot->f4c = 0;
    gWorldMap->markerEffectSlot->scale = ((i << 12) / 256) + 0x1000;
    gWorldMap->areaScalePivotX = (s32)((u32)gWorldMap->areaTranslationX + ((u32)gWorldMap->areaPivotDeltaX << 12));
    gWorldMap->areaScalePivotY = (s32)((u32)gWorldMap->areaTranslationY + ((u32)gWorldMap->areaPivotDeltaY << 12));
    gWorldMap->areaScale = areaEffectSlot->scale;
    j = 0;
    goto jc;
jb:
    {
        WorldMapEffectTransformAccess *effectSlot = gWorldMap->a1c4[j];
        if (effectSlot != 0) {
            effectSlot->scale = areaEffectSlot->scale;
            effectSlot->f4c = H8(gWorldMap)->f378;
        }
        effectSlot = gWorldMap->a204[j];
        if (effectSlot != 0) {
            effectSlot->scale = areaEffectSlot->scale;
            effectSlot->f4c = H8(gWorldMap)->f378;
        }
    }
    j++;
jc:
    if (j < 0x10) goto jb;
    j = 0;
    goto kc;
kb:
    {
        WorldMapEffectTransformAccess *effectSlot = gWorldMap->a254[j];
        j++;
        effectSlot->f4c = gWorldMap->markerEffectSlot->f4c;
        effectSlot->scale = gWorldMap->markerEffectSlot->scale;
    }
kc:
    if (j < gWorldMap->listedEffectCount) goto kb;
    WorldMap_BlendPalette(gWorldMap->c4, gWorldMap->c8, (u16 *)gWorldMap, i, 0x40);
    WorldMap_BlendPalette(gWorldMap->c0, gWorldMap->c8, (u16 *)gWorldMap + 0x20, i, 0x40);
    WorldMap_BlendPalette(gWorldMap->cc, gWorldMap->d0, (u16 *)gWorldMap + 0x40, i, 0x40);
    UiTexture_ReplacePaletteFromMemory(gWorldMap->f178, gWorldMap->bfd, gWorldMap, 0x40);
    UiTexture_ReplacePaletteFromMemory(gWorldMap->f178, gWorldMap->bfc, (u16 *)gWorldMap + 0x20, 0x40);
    UiTexture_ReplacePaletteFromMemory(gWorldMap->f184, gWorldMap->bff, (u16 *)gWorldMap + 0x40, 0x40);
    if (animate != 0) self->yieldCallback(1);
    i += 8;
cond:
    if (i <= 0x100) goto body;
    {
        s32 nodeByteOffset = (s32)((u32)nodeIndex * 0x30u);
        WorldMapEnterAreaAccess *state = gWorldMap;
        AreaNodePositionAccess *nodePosition = (AreaNodePositionAccess *)((u8 *)H8(state)->f360 + nodeByteOffset);
        state->cursorEffectSlot->positionX = (s32)((u32)nodePosition->cursorX << 12);
        state = gWorldMap;
        nodePosition = (AreaNodePositionAccess *)((u8 *)H8(state)->f360 + nodeByteOffset);
        state->cursorEffectSlot->positionY = (s32)((u32)nodePosition->cursorY << 12);
        gWorldMap->cursorEffectSlot->verticalOffset = 0;
        gWorldMap->cursorEffectSlot->transformMode = 1;
        ((WorldMapEffectTransformAccess *)H8(gWorldMap)->effectSlot)->f4c = 0x1f;
        WorldMap_ReleaseListedEffects();
        gWorldMap->zoomPivotX = 0;
        gWorldMap->zoomPivotY = 0;
    }
}
