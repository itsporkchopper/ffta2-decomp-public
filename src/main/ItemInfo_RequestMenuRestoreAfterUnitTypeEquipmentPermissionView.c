#include "types.h"

extern void MenuTransition_Start(s32 a, s32 b);

void ItemInfo_RequestMenuRestoreAfterUnitTypeEquipmentPermissionView(void)
{
    MenuTransition_Start(4, 0);
}
