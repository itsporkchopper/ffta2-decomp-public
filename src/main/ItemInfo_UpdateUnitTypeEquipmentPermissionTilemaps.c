#include "types.h"

typedef struct {
    u8 pad0[0x14];
    s32 f14;
    s32 f18;
    s32 f1c;
    u8 pad1[0x1c];
    s32 f3c;
    s32 f40;
    s32 f44;
} G;

extern struct { u8 pad[4]; u16 itemId; } gItemInfoState;
extern struct {
    u8 pad0[0x14];
    s32 bg0TilemapByteCount;
    s32 bg0TilemapDataAddress;
    s32 bg0ScreenByteOffset;
    u8 pad1[0x1c];
    s32 bg2TilemapByteCount;
    s32 bg2TilemapDataAddress;
    s32 bg2ScreenByteOffset;
} gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad;
extern const u8 gJobLabelIdsByAtlasIndexStorage[];
extern u16 *ItemData_GetRecord(u32);
extern u8 *JobLabel_GetUnitTypes(u32);
extern u8 *SystemData_GetUnitTypeRequirementRecord(u32);
extern u32 UnitData_GetProperty(s32, u32, u32);
extern s32 UnitRoster_FindByProperty(s32, u32);
extern s32 SaveData_GetFlag(u32);
extern u8 *Mem_AllocByCategory(s32, s32);
extern void MI_CpuCopy8(s32, void *, s32);
extern void TransferQueue_PushAndFree(s32, s32, void *, s32);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_loop_invariants off
void ItemInfo_UpdateUnitTypeEquipmentPermissionTilemaps(void)
{
    u8 *bg2TilemapBuffer;
    u8 *permissionTilemapBuffers[2];
    u32 labelAtlasIndex;
    u8 *unavailableTilemapBuffer;
    u32 jobLabelId;
    u32 id, unitTypeId;
    u32 requirementRecordIndex;
    s32 blockRowByteOffset;
    u16 itemEquipmentPermissionIndex;
    u8 *requirementRecord;
    u32 requiredSaveFlagId, requiredTemplateId;
    s32 tilemapIndex;
    u32 upperRowByteOffset, lowerRowByteOffset;
    s32 requirementsMet;
    u32 equipmentPermissionValue;
    u32 tileColumnIndex;

    itemEquipmentPermissionIndex = *ItemData_GetRecord(gItemInfoState.itemId);
    permissionTilemapBuffers[0] = Mem_AllocByCategory(gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad.bg0TilemapByteCount, 0);
    MI_CpuCopy8(gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad.bg0TilemapDataAddress, permissionTilemapBuffers[0], gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad.bg0TilemapByteCount);
    bg2TilemapBuffer = Mem_AllocByCategory(gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad.bg2TilemapByteCount, 0);
    permissionTilemapBuffers[1] = bg2TilemapBuffer;
    MI_CpuCopy8(gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad.bg2TilemapDataAddress, bg2TilemapBuffer, gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad.bg2TilemapByteCount);
    labelAtlasIndex = 0;
    goto cond;
body:
    {
        unitTypeId = *JobLabel_GetUnitTypes(jobLabelId);
        requirementRecordIndex = UnitData_GetProperty(0, unitTypeId, 0x87) & 0xff;
        requirementRecord = SystemData_GetUnitTypeRequirementRecord(requirementRecordIndex);
        requiredSaveFlagId = *(u16 *)requirementRecord;
        requirementRecord = SystemData_GetUnitTypeRequirementRecord(requirementRecordIndex);
        requiredTemplateId = requirementRecord[4];
        if (((s32)labelAtlasIndex >> 2) & 1) {
            blockRowByteOffset = ((s32)labelAtlasIndex >> 3) * 0xc0;
            upperRowByteOffset = blockRowByteOffset + (((u32)labelAtlasIndex << 29) >> 25) + 0x40;
            tilemapIndex = 1;
        } else {
            blockRowByteOffset = ((s32)labelAtlasIndex >> 3) * 0xc0;
            upperRowByteOffset = blockRowByteOffset + (((u32)labelAtlasIndex << 29) >> 25);
            tilemapIndex = 0;
        }
        lowerRowByteOffset = upperRowByteOffset + 0x40;
        if (unitTypeId == 0x91) {
            requirementsMet = UnitRoster_FindByProperty(4, 7) != 0;
        } else {
            if (requiredSaveFlagId != 0) {
                if (SaveData_GetFlag(requiredSaveFlagId) == 0) goto zero;
            }
            if (requiredTemplateId != 0) {
                if (UnitRoster_FindByProperty(4, requiredTemplateId) == 0) goto zero;
            }
            requirementsMet = 1;
            goto done;
zero:
            requirementsMet = 0;
done:;
        }
        if (requirementsMet != 0) {
            equipmentPermissionValue = UnitData_GetProperty(0, unitTypeId, itemEquipmentPermissionIndex + 0x8f);
            if (gItemInfoState.itemId == 0) equipmentPermissionValue = 0;
            tileColumnIndex = 0;
            goto c1;
b1:
            {
                u32 upperCellByteOffset, lowerCellByteOffset;
                u16 sourceTilemapEntry;
                upperCellByteOffset = upperRowByteOffset + tileColumnIndex * 2;
                sourceTilemapEntry = *(u16 *)&permissionTilemapBuffers[tilemapIndex][upperCellByteOffset];
                lowerCellByteOffset = lowerRowByteOffset + tileColumnIndex * 2;
                tileColumnIndex++;
                *(u16 *)&permissionTilemapBuffers[tilemapIndex][upperCellByteOffset] = (sourceTilemapEntry & 0xfff) | ((3 - equipmentPermissionValue) << 12);
                *(u16 *)&permissionTilemapBuffers[tilemapIndex][lowerCellByteOffset] = (*(u16 *)&permissionTilemapBuffers[tilemapIndex][lowerCellByteOffset] & 0xfff) | ((3 - equipmentPermissionValue) << 12);
            }
c1:
            if ((s32)tileColumnIndex < 8) goto b1;
        } else {
            unavailableTilemapBuffer = permissionTilemapBuffers[tilemapIndex];
            tileColumnIndex = 0;
            goto c2;
b2:
            *(u16 *)&unavailableTilemapBuffer[upperRowByteOffset + tileColumnIndex * 2] = (0x3c0 + tileColumnIndex + tilemapIndex * 8) | 0x3000;
            *(u16 *)&unavailableTilemapBuffer[lowerRowByteOffset + tileColumnIndex * 2] = (0x3e0 + tileColumnIndex + tilemapIndex * 8) | 0x3000;
            tileColumnIndex++;
c2:
            if ((s32)tileColumnIndex < 8) goto b2;
        }
    }
    labelAtlasIndex++;
cond:
    jobLabelId = gJobLabelIdsByAtlasIndexStorage[labelAtlasIndex];
    if (jobLabelId != 0) goto body;
    TransferQueue_PushAndFree(0x18, gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad.bg0ScreenByteOffset, permissionTilemapBuffers[0], gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad.bg0TilemapByteCount);
    TransferQueue_PushAndFree(0x1a, gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad.bg2ScreenByteOffset, bg2TilemapBuffer, gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad.bg2TilemapByteCount);
}
