#include "types.h"

typedef struct {
    u32 f0;
    u32 f4;
    u8 *f8;
    u32 fc;
    u8 f10;
    u8 f11;
    u8 f12;
    u8 pad13;
    u32 f14;
    u32 pad18;
    u32 pad1c;
    u32 f20;
    u32 f24;
    u32 f28;
} ItemMenuControlAccess;

extern ItemMenuControlAccess gItemMenuControlStateStorage;

extern void ItemMenu_UpdateEquipmentCostColorsTask(void);
extern void Task_Create(s32 heapId, void *entryPoint, s32 stackByteCount, s32 taskId);

void ItemMenu_StartEquipmentCostColorUpdateTask(void)
{
    Task_Create(5, ItemMenu_UpdateEquipmentCostColorsTask, 0x400, 0xaf);
}
