#include "types.h"

extern void ItemInfo_ClearDetailContent(void);
extern void ItemInfo_InitDetailPanel(void);
extern void Bg_SetSubScroll(u32 a, u32 b, u32 c);

void ItemInfo_ResetDetailPanel(void)
{
    ItemInfo_ClearDetailContent();
    ItemInfo_InitDetailPanel();
    Bg_SetSubScroll(3, 0, 0);
}
