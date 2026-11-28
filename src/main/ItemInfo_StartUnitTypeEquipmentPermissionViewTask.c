#include "types.h"

extern struct { u8 pad[0x28]; s32 permissionViewRequested; } gItemInfoState;
extern void ItemInfo_RunUnitTypeEquipmentPermissionViewTask();
extern void *Task_Create(s32, void *, s32, s32);

void ItemInfo_StartUnitTypeEquipmentPermissionViewTask(void)
{
    gItemInfoState.permissionViewRequested = 1;
    Task_Create(3, ItemInfo_RunUnitTypeEquipmentPermissionViewTask, 0x1000, 0xbc);
}
