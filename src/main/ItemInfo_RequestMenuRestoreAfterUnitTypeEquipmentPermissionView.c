#include "types.h"

extern void MenuTransition_Start(s32 transitionMode, s32 task);

void ItemInfo_RequestMenuRestoreAfterUnitTypeEquipmentPermissionView(void)
{
    MenuTransition_Start(4, 0);
}
