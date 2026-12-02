#include "types.h"

typedef struct { u32 f0; u32 f4; u32 placementMode; u16 xPlacementOperand; u16 yPlacementOperand; } UiNumericWindowConfigurationView;

extern void MI_CpuFill8(void *, u32, u32);
extern void UiWindow_GetOrCreateNumericWindow(u32, void *);

void ItemMenu_ShowHelpNumericWindow(u16 xPlacementOperand, u16 yPlacementOperand)
{
    UiNumericWindowConfigurationView numericWindowConfiguration;
    MI_CpuFill8(&numericWindowConfiguration, 0, 0x10);
    numericWindowConfiguration.f0 = 0;
    numericWindowConfiguration.f4 = 0;
    numericWindowConfiguration.placementMode = 3;
    numericWindowConfiguration.xPlacementOperand = xPlacementOperand;
    numericWindowConfiguration.yPlacementOperand = yPlacementOperand;
    UiWindow_GetOrCreateNumericWindow(0, &numericWindowConfiguration);
}
