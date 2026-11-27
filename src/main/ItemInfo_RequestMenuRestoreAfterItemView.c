#include "types.h"

extern void MenuTransition_Start(s32 a, s32 b);

void ItemInfo_RequestMenuRestoreAfterItemView(void)
{
    MenuTransition_Start(3, 0);
}
