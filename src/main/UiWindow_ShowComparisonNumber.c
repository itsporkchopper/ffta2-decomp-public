#include "types.h"
#pragma opt_propagation off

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
    u32 equipmentCostTotal;
} ItemMenuControlAccess;

extern ItemMenuControlAccess gItemMenuControlStateStorage;

typedef struct { u32 valueSourceMode; u32 localValue; u32 placementMode; u16 xPlacementOperand; u16 yPlacementOperand; } UiNumericWindowConfiguration;
extern void MI_CpuFill8(void *destination, s32 fillValue, s32 byteCount);
extern void UiWindow_GetOrCreateNumericWindow(s32 displayType, UiNumericWindowConfiguration *configuration);
extern void ItemMenu_StartEquipmentCostColorUpdateTask(void);

void UiWindow_ShowComparisonNumber(u16 xPlacementOperand, u16 yPlacementOperand)
{
    UiNumericWindowConfiguration configuration;
    ItemMenuControlAccess *itemMenuControl;
    MI_CpuFill8(&configuration, 0, 0x10);
    itemMenuControl = &gItemMenuControlStateStorage;
    configuration.valueSourceMode = 1;
    configuration.localValue = itemMenuControl->equipmentCostTotal;
    configuration.placementMode = 3;
    configuration.xPlacementOperand = xPlacementOperand;
    configuration.yPlacementOperand = yPlacementOperand;
    UiWindow_GetOrCreateNumericWindow(3, &configuration);
    ItemMenu_StartEquipmentCostColorUpdateTask();
}
