#include "types.h"

extern s32 MenuTransition_Start(s32 transitionMode, s32 taskContextAddress);
extern void ItemInfo_SetUnit(s32 unit);

s32 ItemInfo_RequestItemToUnitViewTransition(s32 unit)
{
    s32 transitionStartResult = MenuTransition_Start(0x12, 0);
    ItemInfo_SetUnit(unit);
    return transitionStartResult;
}
