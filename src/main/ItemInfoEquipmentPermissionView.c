#include "item_data.h"
#include "unit_data.h"
#include "item_info_view_resources.h"

typedef struct {
    u8 pad0[4];
    u16 itemId;
    u8 pad06[0x20 - 6];
    s32 taskActive;
    u8 pad24[4];
    s32 permissionViewRequested;
    s32 shutdownRequested;
    u8 pad30[8];
    s32 fullRefreshRequested;
    s32 ready;
} ItemInfoPermissionViewState;

typedef struct {
    u8 pad[0xc];
    void (*yieldCallback)(s32);
} ItemInfoTask;

extern ItemInfoPermissionViewState gItemInfoState;
extern MenuGraphicsPaletteResource gItemInfoUnitTypeEquipmentPermissionPaletteLoad;
extern MenuGraphicsCharacterResource gItemInfoUnitTypeEquipmentPermissionCharacterLoad;
extern MenuGraphicsTilemapResource gItemInfoUnitTypeEquipmentPermissionBg2TilemapLoad;
extern u8 gJobLabelIdsByAtlasIndexStorage[];

#define PERMISSION_TILEMAP_LOADS (gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad.equipmentPermissionTilemapLoads)

extern u32 UnitData_GetProperty(s32, u32, u32);
extern s32 UnitRoster_FindByProperty(s32, u32);
extern s32 SaveData_GetFlag(u32);
extern u8 *Mem_AllocByCategory(s32, s32);
extern void MI_CpuCopy8(void *source, void *destination, u32 byteCount);
extern void MI_CpuFill8(void *, s32, s32);
extern void TransferQueue_PushAndFree(s32, s32, void *, s32);
extern void Bg_ConfigureSubLayout(s32);
extern void MenuGraphics_BeginResourceLoad(void *, s32, s32);
extern void ItemInfo_BeginSharedGraphicsLoad(void);
extern s32 MenuGraphics_FinishResourceLoad(MenuGraphicsPaletteResource *);
extern s32 MenuGraphics_FinishCharacterLoad(MenuGraphicsCharacterResource *);
extern s32 MenuGraphics_FinishTilemapLoad(MenuGraphicsTilemapResource *);
extern s32 ItemInfo_PollSharedGraphicsLoad(void);
extern void MenuGraphics_QueueSubBgPalette(MenuGraphicsPaletteResource *);
extern void MenuGraphics_QueueSubBgCharacters(MenuGraphicsCharacterResource *, u32);
extern void MenuGraphics_QueueSubBgTilemap(MenuGraphicsTilemapResource *, u32);
extern s32 MenuGraphics_PollPaletteTransfer(MenuGraphicsPaletteResource *);
extern s32 MenuGraphics_PollCharacterTransfer(MenuGraphicsCharacterResource *);
extern s32 MenuGraphics_PollTilemapTransfer(MenuGraphicsTilemapResource *);
extern void *Task_Create(s32, void *, s32, s32);
extern void ItemInfo_ReleaseSharedGraphics(void);
extern void MenuGraphics_ReleaseSubBgPalette(MenuGraphicsPaletteResource *, s32);
extern void MenuGraphics_ReleaseSubBgCharacters(MenuGraphicsCharacterResource *, u32, s32);
extern void MenuGraphics_ReleaseSubBgTilemap(MenuGraphicsTilemapResource *, u32, s32);
extern void MenuGraphics_ResetSubDisplay(void);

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
    UnitTypeRequirementRecord *requirementRecord;
    u32 requiredSaveFlagId, requiredTemplateId;
    s32 tilemapIndex;
    u32 upperRowByteOffset, lowerRowByteOffset;
    s32 requirementsMet;
    u32 equipmentPermissionValue;
    u32 tileColumnIndex;

    itemEquipmentPermissionIndex = ItemData_GetRecord(gItemInfoState.itemId)->type;
    permissionTilemapBuffers[0] = Mem_AllocByCategory(PERMISSION_TILEMAP_LOADS[0].tilemapByteCount, 0);
    MI_CpuCopy8(PERMISSION_TILEMAP_LOADS[0].tilemapData, permissionTilemapBuffers[0], PERMISSION_TILEMAP_LOADS[0].tilemapByteCount);
    bg2TilemapBuffer = Mem_AllocByCategory(PERMISSION_TILEMAP_LOADS[1].tilemapByteCount, 0);
    permissionTilemapBuffers[1] = bg2TilemapBuffer;
    MI_CpuCopy8(PERMISSION_TILEMAP_LOADS[1].tilemapData, bg2TilemapBuffer, PERMISSION_TILEMAP_LOADS[1].tilemapByteCount);
    labelAtlasIndex = 0;
    goto cond;
body:
    {
        unitTypeId = JobLabel_GetUnitTypes(jobLabelId)->unitTypes[0];
        requirementRecordIndex = UnitData_GetProperty(0, unitTypeId, 0x87) & 0xff;
        requirementRecord = SystemData_GetUnitTypeRequirementRecord(requirementRecordIndex);
        requiredSaveFlagId = requirementRecord->prerequisiteSaveFlagIndex;
        requirementRecord = SystemData_GetUnitTypeRequirementRecord(requirementRecordIndex);
        requiredTemplateId = requirementRecord->firstAllowedTemplateId;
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
    TransferQueue_PushAndFree(0x18, PERMISSION_TILEMAP_LOADS[0].screenOffset, permissionTilemapBuffers[0], PERMISSION_TILEMAP_LOADS[0].tilemapByteCount);
    TransferQueue_PushAndFree(0x1a, PERMISSION_TILEMAP_LOADS[1].screenOffset, bg2TilemapBuffer, PERMISSION_TILEMAP_LOADS[1].tilemapByteCount);
}
#pragma opt_loop_invariants reset
#pragma opt_propagation reset
#pragma opt_lifetimes reset
#pragma opt_strength_reduction reset

void ItemInfo_RunUnitTypeEquipmentPermissionViewTask(ItemInfoTask *task)
{
    s32 yieldFrames;
    gItemInfoState.taskActive = 1;
    gItemInfoState.ready = 0;
    gItemInfoState.shutdownRequested = 0;
    Bg_ConfigureSubLayout(4);
    MI_CpuFill8(&gItemInfoUnitTypeEquipmentPermissionPaletteLoad, 0, sizeof(gItemInfoUnitTypeEquipmentPermissionPaletteLoad));
    gItemInfoUnitTypeEquipmentPermissionPaletteLoad.paletteOffset = -1;
    gItemInfoUnitTypeEquipmentPermissionPaletteLoad.heapId = 5;
    MI_CpuFill8(&gItemInfoUnitTypeEquipmentPermissionCharacterLoad, 0, sizeof(gItemInfoUnitTypeEquipmentPermissionCharacterLoad));
    gItemInfoUnitTypeEquipmentPermissionCharacterLoad.characterOffset = -1;
    MI_CpuFill8(&PERMISSION_TILEMAP_LOADS[0], 0, sizeof(PERMISSION_TILEMAP_LOADS[0]));
    PERMISSION_TILEMAP_LOADS[0].screenOffset = -1;
    PERMISSION_TILEMAP_LOADS[0].heapId = 5;
    PERMISSION_TILEMAP_LOADS[0].allocFromResourceHeap = 1;
    PERMISSION_TILEMAP_LOADS[0].useHeapId = 1;
    MI_CpuFill8(&PERMISSION_TILEMAP_LOADS[1], 0, sizeof(PERMISSION_TILEMAP_LOADS[1]));
    PERMISSION_TILEMAP_LOADS[1].screenOffset = -1;
    PERMISSION_TILEMAP_LOADS[1].heapId = 5;
    PERMISSION_TILEMAP_LOADS[1].allocFromResourceHeap = 1;
    PERMISSION_TILEMAP_LOADS[1].useHeapId = 1;
    MenuGraphics_BeginResourceLoad(&gItemInfoUnitTypeEquipmentPermissionPaletteLoad, 0x41, 2);
    MenuGraphics_BeginResourceLoad(&gItemInfoUnitTypeEquipmentPermissionCharacterLoad, 0x42, 2);
    MenuGraphics_BeginResourceLoad(&PERMISSION_TILEMAP_LOADS[0], 0x43, 2);
    MenuGraphics_BeginResourceLoad(&PERMISSION_TILEMAP_LOADS[1], 0x44, 2);
    ItemInfo_BeginSharedGraphicsLoad();
    for (;;) {
        if (MenuGraphics_FinishResourceLoad(&gItemInfoUnitTypeEquipmentPermissionPaletteLoad) != 0
            && MenuGraphics_FinishCharacterLoad(&gItemInfoUnitTypeEquipmentPermissionCharacterLoad) != 0
            && MenuGraphics_FinishTilemapLoad(&PERMISSION_TILEMAP_LOADS[0]) != 0
            && MenuGraphics_FinishTilemapLoad(&PERMISSION_TILEMAP_LOADS[1]) != 0) break;
        task->yieldCallback(1);
    }
    yieldFrames = 1;
    goto c1;
b1:
    task->yieldCallback(yieldFrames);
c1:
    if (ItemInfo_PollSharedGraphicsLoad() == 0) goto b1;
    MenuGraphics_QueueSubBgPalette(&gItemInfoUnitTypeEquipmentPermissionPaletteLoad);
    MenuGraphics_QueueSubBgCharacters(&gItemInfoUnitTypeEquipmentPermissionCharacterLoad, 0);
    MenuGraphics_QueueSubBgTilemap(&PERMISSION_TILEMAP_LOADS[0], 0);
    MenuGraphics_QueueSubBgTilemap(&PERMISSION_TILEMAP_LOADS[1], 2);
    for (;;) {
        if (MenuGraphics_PollPaletteTransfer(&gItemInfoUnitTypeEquipmentPermissionPaletteLoad) != 0
            && MenuGraphics_PollCharacterTransfer(&gItemInfoUnitTypeEquipmentPermissionCharacterLoad) != 0
            && MenuGraphics_PollTilemapTransfer(&PERMISSION_TILEMAP_LOADS[0]) != 0
            && MenuGraphics_PollTilemapTransfer(&PERMISSION_TILEMAP_LOADS[1]) != 0) break;
        task->yieldCallback(1);
    }
    ItemInfo_UpdateUnitTypeEquipmentPermissionTilemaps();
    gItemInfoState.ready = 1;
    goto c2;
b2:
    if (gItemInfoState.fullRefreshRequested != 0) {
        gItemInfoState.fullRefreshRequested = 0;
        ItemInfo_UpdateUnitTypeEquipmentPermissionTilemaps();
    }
    task->yieldCallback(1);
c2:
    if (gItemInfoState.shutdownRequested == 0) goto b2;
    gItemInfoState.taskActive = 0;
    gItemInfoState.permissionViewRequested = 0;
}

void ItemInfo_StartUnitTypeEquipmentPermissionViewTask(void)
{
    gItemInfoState.permissionViewRequested = 1;
    Task_Create(3, ItemInfo_RunUnitTypeEquipmentPermissionViewTask, 0x1000, 0xbc);
}

void ItemInfo_StopUnitTypeEquipmentPermissionView(void)
{
    ItemInfo_ReleaseSharedGraphics();
    MenuGraphics_ReleaseSubBgPalette(&gItemInfoUnitTypeEquipmentPermissionPaletteLoad, 0);
    MenuGraphics_ReleaseSubBgCharacters(&gItemInfoUnitTypeEquipmentPermissionCharacterLoad, 0, 0);
    MenuGraphics_ReleaseSubBgTilemap(&PERMISSION_TILEMAP_LOADS[0], 0, 0);
    MenuGraphics_ReleaseSubBgTilemap(&gItemInfoUnitTypeEquipmentPermissionBg2TilemapLoad, 2, 0);
    MenuGraphics_ResetSubDisplay();
    gItemInfoState.shutdownRequested = 1;
    gItemInfoState.ready = 0;
}

#undef PERMISSION_TILEMAP_LOADS
