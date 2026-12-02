#include "types.h"

extern void MenuTransition_Start(s32 transitionMode, s32 task);

void ItemInfo_RequestMenuRestoreAfterItemView(void)
{
    MenuTransition_Start(3, 0);
}
