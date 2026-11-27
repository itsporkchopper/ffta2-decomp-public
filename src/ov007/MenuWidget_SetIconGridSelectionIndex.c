#include "types.h"

extern void UiList_SetScrollAndSelection(u32 a, u32 b, s32 c, u32 d);

void MenuWidget_SetIconGridSelectionIndex(u8 *o, s32 c)
{
    u32 p;
    if (o == 0) {
        return;
    }
    p = *(u32 *)(o + 0x88);
    if (p == 0) {
        return;
    }
    if (c < 0 || c >= 0x190) {
        return;
    }
    UiList_SetScrollAndSelection(p, 0, c, 0);
}
