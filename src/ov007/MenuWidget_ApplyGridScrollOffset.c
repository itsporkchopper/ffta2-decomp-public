#include "types.h"

extern void MenuWidget_SetMaskedIconListScrollOffset(u32 a);
extern void MenuWidget_SetListHostScrollOffset(u32 a, s32 b, s32 c);
extern void MenuWidget_SetScrollIndicatorVisibility(u32 a, u32 b, u32 c);
extern void MenuWidget_SetOscillatingCellOverlayOrigin(u32 a, s32 b, s32 c);
extern void MenuWidget_SetCellOverlayOrigin(u32 a, s32 b, s32 c);

void MenuWidget_ApplyGridScrollOffset(u8 *p, s32 a, s32 b)
{
    s32 na;
    s32 nb;
    MenuWidget_SetMaskedIconListScrollOffset(*(u32 *)(p + 0x720));
    MenuWidget_SetListHostScrollOffset(*(u32 *)(p + 0x724), a, b);
    na = -a;
    nb = -b;
    MenuWidget_SetScrollIndicatorVisibility(*(u32 *)(p + 0x70c), 0, na > *(s16 *)(p + 0x6d0));
    MenuWidget_SetScrollIndicatorVisibility(*(u32 *)(p + 0x70c), 1, na < *(s16 *)(p + 0x6d4));
    MenuWidget_SetScrollIndicatorVisibility(*(u32 *)(p + 0x70c), 2, nb > *(s16 *)(p + 0x6d2));
    MenuWidget_SetScrollIndicatorVisibility(*(u32 *)(p + 0x70c), 3, nb < *(s16 *)(p + 0x6d6));
    *(s16 *)(p + 0x706) = na;
    *(s16 *)(p + 0x708) = nb;
    if (*(u32 *)(p + 0x720) != 0 && *(u32 *)(p + 0x718) != 0) {
        MenuWidget_SetOscillatingCellOverlayOrigin(*(u32 *)(p + 0x718), a, b);
        MenuWidget_SetCellOverlayOrigin(*(u32 *)(p + 0x71c), a, b);
    }
}
