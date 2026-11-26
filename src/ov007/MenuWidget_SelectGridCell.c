#include "types.h"

extern void MenuWidget_PopulateItemIconTextList(u32 o, u32 id);
extern void MenuWidget_SetTextPanelHostVisibility(u32 o, u32 v);
extern u16 MenuWidget_ScrollGridSelectionIntoView(u8 *p, u32 a, u32 b);
extern void MenuWidget_StartGridCellOverlayMove(u8 *p, s32 a, u32 b);

BOOL MenuWidget_SelectGridCell(u8 *p, s32 idx, u32 c)
{
    u16 id;
    u32 r;
    if (p == 0) {
        return 0;
    }
    if (idx < 0) {
        return 0;
    }
    if (idx >= 0x190) {
        return 0;
    }
    id = *(u16 *)(p + 0x88 + idx * 4);
    if (*(u32 *)(p + 0x710) != 0) {
        MenuWidget_PopulateItemIconTextList(*(u32 *)(p + 0x710), id);
    }
    if (*(u32 *)(p + 0x714) != 0) {
        MenuWidget_SetTextPanelHostVisibility(*(u32 *)(p + 0x714), id != 0xffff);
    }
    r = MenuWidget_ScrollGridSelectionIntoView(p, 1, c);
    if (r == 0) {
        r = 4;
    }
    MenuWidget_StartGridCellOverlayMove(p, idx, r);
    *(u16 *)(p + 0x704) = idx;
    if (id != 0xffff) {
        *(u16 *)(p + 0x86) = id;
    }
    *(s32 *)(p + 0x6cc) = -1;
    return 1;
}
