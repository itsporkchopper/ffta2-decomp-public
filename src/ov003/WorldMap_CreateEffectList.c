#include "types.h"
#pragma opt_propagation off
#pragma opt_strength_reduction off

typedef struct WorldMapListedEffectSlotPrefixView {
    s16 active, transformMode;
    s32 positionX, positionY;
    u8 padc[4];
    s32 effectHandle;
    u8 pad14[0x44 - 0x14];
    s32 scale, depth;
} WorldMapListedEffectSlotPrefixView;
typedef struct WorldMapListedEffectStatePrefixView {
    u8 pad0[0xd8]; u8 *worldPointData;
    u8 pad1[0x254 - 0xdc]; WorldMapListedEffectSlotPrefixView *listedEffectSlots[32];
    s32 listedEffectCount;
} WorldMapListedEffectStatePrefixView;
typedef struct { s16 x, y; } WorldMapEffectListPoint;

extern WorldMapListedEffectStatePrefixView *gWorldMap;
extern s8 gWorldMapAreaPointIndices[];
extern s32 SaveData_GetFlag(u32);
extern WorldMapListedEffectSlotPrefixView *WorldMap_AllocateEffectSlot(void);
extern s32 EfxCommon_CreateInstanceHandleThunk(s32, void *, void *);
extern void EfxCommon_StartCachedInstanceSequenceFromByteId(s32, s32);

void WorldMap_CreateEffectList(void)
{
    s32 saveFlagId;
    s32 areaPointIndex;
    s32 pointIndex;
    WorldMapEffectListPoint *pointTable;
    WorldMapListedEffectSlotPrefixView *effectSlot;
    s32 pointByteOffset;
    WorldMapEffectListPoint *point;
    saveFlagId = 0x63a;
    areaPointIndex = 0;
    pointTable = (WorldMapEffectListPoint *)(gWorldMap->worldPointData + 8);
    gWorldMap->listedEffectCount = 0;
    goto cond;
body:
    if (SaveData_GetFlag((u16)saveFlagId) != 0) {
        pointIndex = gWorldMapAreaPointIndices[areaPointIndex];
        if (pointIndex > -1) {
            pointByteOffset = pointIndex << 2;
            point = (WorldMapEffectListPoint *)((u8 *)pointTable + pointByteOffset);
            effectSlot = WorldMap_AllocateEffectSlot();
            gWorldMap->listedEffectSlots[gWorldMap->listedEffectCount] = effectSlot;
            gWorldMap->listedEffectCount++;
            effectSlot->scale = 0x1000;
            effectSlot->transformMode = 0;
            effectSlot->positionX = *(s16 *)((u8 *)pointTable + pointByteOffset) << 12;
            effectSlot->positionY = point->y << 12;
            effectSlot->depth = 0x15bf0;
            effectSlot->effectHandle = EfxCommon_CreateInstanceHandleThunk(12, (u8 *)effectSlot + 0x14, (u8 *)effectSlot + 0x4c);
            EfxCommon_StartCachedInstanceSequenceFromByteId(effectSlot->effectHandle, 1);
        }
    }
    saveFlagId++;
    areaPointIndex++;
cond:
    if (saveFlagId <= 0x63a + 0x19) goto body;
}
