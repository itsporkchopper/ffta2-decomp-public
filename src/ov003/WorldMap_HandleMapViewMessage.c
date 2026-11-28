#include "types.h"
#pragma opt_lifetimes off
#pragma opt_strength_reduction off

typedef struct { s16 x, y; u16 width, height; } AreaElementRectAccess;
typedef struct { s16 x, y; } WorldMapPointAccess;
typedef struct { u8 b0; u8 firstNodeIndex; u8 lastNodeIndex; u8 b3; u8 pad4[4]; } AreaNodeRangeAccess;
typedef struct { u8 pad0[3]; u8 linkedAreaId; u8 pad4[0x18 - 4]; } AreaNodeLinkAccess;

typedef struct {
    u8 pad[4];
    s16 x;
    s16 y;
    u16 width;
    u16 height;
} LayoutBoundsAccess;

typedef struct {
    u8 pad0[8];
    u32 lo : 22;
    u32 enabled : 1;
    u32 hi : 9;
    s16 x;
    s16 y;
    u16 width;
    u16 height;
} MapAreaElementAccess;

typedef struct {
    u8 pad[0x1c];
    s16 x;
    s16 y;
    u8 pad20[0x24 - 0x20];
    u8 sub[0x6b - 0x24];
    u8 processingGroup;
    s16 pivotX;
    s16 pivotY;
    u32 drawDepthBase;
} MapViewWindowAccess;

typedef struct {
    u8 pad0[0xd8];
    u8 *worldPointData;
    u8 pad_dc[0xec - 0xdc];
    s32 scrollX;
    s32 scrollY;
    s32 horizontalScrollExtent;
    s32 verticalScrollExtent;
    u8 cursorAreaPaletteBank;
    u8 otherAreaPaletteBank;
    u8 bfe;
    u8 baseElementGroupPaletteBank;
    s16 cursorAreaId;
    s16 viewAreaId;
    u8 pad_104[0x110 - 0x104];
    float zoom;
    u8 pad114[0x13c - 0x114];
    AreaNodeRangeAccess *areaNodeRanges;
    AreaNodeLinkAccess *nodeDefinitions;
    u8 pad144[0x18c - 0x144];
    s32 worldGraLayoutResource;
    u8 pad190[0x83a0 - 0x190];
    AreaElementRectAccess areaElementRects[0x15];
    u8 pad_8448[0x8448 - 0x83a0 - 0x15 * 8];
    s8 areaIntensityPulseFlags[0x15];
    u8 pad_845d[0x8460 - 0x8448 - 0x15];
    s32 areaPulseUpdatePhase;
    s32 areaPulseIntensityWeight;
    s32 areaPulseIncreasing;
} WorldMapViewAccess;

extern WorldMapViewAccess *gWorldMap;
extern const s8 gWorldMapAreaPointIndices[];
extern const s8 gWorldMapAreaElementIds[];

extern LayoutBoundsAccess *UiElements_BuildFromLayout(void *, s32, s32, void *);
extern void UiObj_SetRect(MapViewWindowAccess *, s32, s32, u32, u32);
extern MapAreaElementAccess *UiElement_FindById(void *, s32);
extern void *UiElement_GetFollowingElement(void *, s32);
extern s32 UiElement_GetAssociatedMatchCount(void *);
extern void UiImage_SetPaletteBank(void *, u32);
extern void UiElement_SetIntensityWeight(void *, u32);
extern s32 WorldMap_GetNodeSaveFlag4E0(s32);
extern s32 EventScript_GetWorldMapShipLineTravelMode(void);
extern u8 SaveData_GetByteVariable(u32);
extern s32 WorldMap_IsAreaEntryEnabled(s32);
extern void UiObj_SetXYScaleF32(MapViewWindowAccess *, float);
extern s32 Stub_ReturnZero(MapViewWindowAccess *, s32);

s32 WorldMap_HandleMapViewMessage(MapViewWindowAccess *mapViewWindow, s32 *message)
{
    s32 i;
    s32 j;
    s32 areaId;
    AreaNodeRangeAccess *linkedAreaRange;
    MapAreaElementAccess *areaElement;
    s32 r8;
    s32 linkedAreaId;
    AreaNodeRangeAccess *areaRange;
    LayoutBoundsAccess *layoutBounds;
    s32 layoutResource;

    switch (*message) {
    case 1:
        goto case1;
    case 8:
        goto case8;
    }
    goto deflt;
case1:
        layoutResource = gWorldMap->worldGraLayoutResource;
        if (mapViewWindow == 0) {
            layoutBounds = 0;
        } else {
            layoutBounds = UiElements_BuildFromLayout(&mapViewWindow->sub, layoutResource, 0, mapViewWindow);
        }
        if (mapViewWindow != 0) mapViewWindow->drawDepthBase = 0x40000;
        if (mapViewWindow != 0) mapViewWindow->processingGroup = 1;
        UiObj_SetRect(mapViewWindow, layoutBounds->x, layoutBounds->y, layoutBounds->width, layoutBounds->height);
        gWorldMap->horizontalScrollExtent = layoutBounds->width - 0x100;
        gWorldMap->verticalScrollExtent = layoutBounds->height - 0xc0;
        i = 1;
        goto c1;
    b1:
        areaElement = UiElement_FindById(&mapViewWindow->sub, gWorldMapAreaElementIds[i]);
        gWorldMap->areaElementRects[i].x = areaElement->x;
        gWorldMap->areaElementRects[i].y = areaElement->y;
        gWorldMap->areaElementRects[i].width = areaElement->width;
        gWorldMap->areaElementRects[i].height = areaElement->height;
        i++;
    c1:
        if ((u32)i < 0x15) goto b1;
    goto fin;
case8:
    if (gWorldMap->areaPulseUpdatePhase == 0) {
        if (gWorldMap->areaPulseIncreasing == 0) {
            gWorldMap->areaPulseIntensityWeight -= 1;
            if (gWorldMap->areaPulseIntensityWeight < 10) {
                gWorldMap->areaPulseIntensityWeight = 11;
                gWorldMap->areaPulseIncreasing = 1;
            }
        } else {
            gWorldMap->areaPulseIntensityWeight += 1;
            if (gWorldMap->areaPulseIntensityWeight > 0x1f) {
                gWorldMap->areaPulseIntensityWeight = 0x1e;
                gWorldMap->areaPulseIncreasing = 0;
            }
        }
    }
    gWorldMap->areaPulseUpdatePhase += 1;
    gWorldMap->areaPulseUpdatePhase = gWorldMap->areaPulseUpdatePhase % 2;
    {
        s32 pointIndex = gWorldMapAreaPointIndices[gWorldMap->viewAreaId];
        WorldMapPointAccess *worldPoints = (WorldMapPointAccess *)(gWorldMap->worldPointData + 8);
        s32 viewPivotY = worldPoints[pointIndex].y;
        s32 viewPivotX = worldPoints[pointIndex].x;
        if (mapViewWindow != 0) {
            mapViewWindow->pivotX = viewPivotX;
            mapViewWindow->pivotY = viewPivotY;
        }
    }
    {
        void *basePaletteElementGroup = UiElement_FindById(&mapViewWindow->sub, 0);
        i = 0;
        goto c2;
    b2:
        UiImage_SetPaletteBank(UiElement_GetFollowingElement(basePaletteElementGroup, i), gWorldMap->baseElementGroupPaletteBank);
        i++;
    c2:
        if (i < UiElement_GetAssociatedMatchCount(basePaletteElementGroup)) goto b2;
    }
    i = 0;
    goto c3;
b3:
    gWorldMap->areaIntensityPulseFlags[i] = 0;
    i++;
c3:
    if (i < 0x15) goto b3;
    areaId = 0;
    goto c4;
b4:
    areaRange = gWorldMap->areaNodeRanges + areaId;
    i = areaRange->firstNodeIndex;
    goto c5;
b5:
    if (WorldMap_GetNodeSaveFlag4E0(i) == 0) goto n5;
    linkedAreaId = gWorldMap->nodeDefinitions[i].linkedAreaId;
    if (linkedAreaId == 0) goto n5;
    linkedAreaRange = gWorldMap->areaNodeRanges + linkedAreaId;
    r8 = linkedAreaRange->firstNodeIndex;
    goto c6;
b6:
    j = gWorldMap->nodeDefinitions[r8].linkedAreaId;
    if (j != 0 && areaId == j && WorldMap_GetNodeSaveFlag4E0(r8) == 0) {
        *(s8 *)((u8 *)gWorldMap + linkedAreaId + 0x8448) = 1;
    }
    r8++;
c6:
    if (r8 <= linkedAreaRange->lastNodeIndex) goto b6;
n5:
    i++;
c5:
    if (i <= areaRange->lastNodeIndex) goto b5;
    areaId++;
c4:
    if (areaId <= 0x14) goto b4;
    r8 = gWorldMap->cursorAreaId;
    if (EventScript_GetWorldMapShipLineTravelMode() != 0 || SaveData_GetByteVariable(0x14) == 1) r8 = -1;
    i = 1;
    goto c7;
b7:
    areaElement = UiElement_FindById(&mapViewWindow->sub, gWorldMapAreaElementIds[i]);
    UiImage_SetPaletteBank(areaElement, (i == r8) ? gWorldMap->cursorAreaPaletteBank : gWorldMap->otherAreaPaletteBank);
    j = WorldMap_IsAreaEntryEnabled(i);
    areaElement->enabled = j;
    if (j != 0) {
        if (gWorldMap->areaIntensityPulseFlags[i] != 0 && r8 >= 0) {
            UiElement_SetIntensityWeight(areaElement, gWorldMap->areaPulseIntensityWeight & 0xff);
        } else {
            UiElement_SetIntensityWeight(areaElement, 0x1f);
        }
    }
    i++;
c7:
    if ((u32)i < 0x15) goto b7;
    UiObj_SetXYScaleF32(mapViewWindow, gWorldMap->zoom);
    mapViewWindow->x = (-gWorldMap->scrollX) / 4096;
    mapViewWindow->y = (-gWorldMap->scrollY) / 4096;
    goto fin;
deflt:
    return Stub_ReturnZero(mapViewWindow, 0);
fin:
    return 0;
}
