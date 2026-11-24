#include "types.h"
#pragma opt_common_subs off
#pragma opt_propagation off

typedef struct { u32 f0; u32 f4; u32 f8; s16 fc; s16 fe; s16 f10; s16 f12; } G;
typedef struct { u8 pad[0x34]; u32 f34; } G6;
extern G gItemInfoDetailPanel[];
extern G6 gItemInfoState[];
extern u32 gItemInfoStatComparison;

extern void Bg_SetSubScroll(u32 a, s32 b, u32 c);
extern u32 Pad_GetPressed(void);
extern void ItemInfo_PreviousAbilityPage(void);
extern void ItemInfo_NextAbilityPage(void);
extern void ItemInfo_ClearDetailContent(void);
extern void ItemInfo_InitDetailPanel(void);
extern void ItemInfo_RequestDetailView(u32 a);

void ItemInfo_UpdateDetailTransition(void)
{
    s16 m;
    u32 one;
    switch (gItemInfoDetailPanel[0].f8) {
    case 0:
        Bg_SetSubScroll(3, 0x7e - gItemInfoDetailPanel[0].fc, 1);
        return;
    case 1:
        gItemInfoDetailPanel[0].fc = gItemInfoDetailPanel[0].fc + gItemInfoDetailPanel[0].f12;
        gItemInfoState[0].f34 = 1;
        m = gItemInfoDetailPanel[0].f10;
        if (gItemInfoDetailPanel[0].fc <= m) {
            gItemInfoDetailPanel[0].fc = m;
            gItemInfoDetailPanel[0].f12 = 0;
            gItemInfoDetailPanel[0].f8 = 2;
        }
        Bg_SetSubScroll(3, 0x7e - gItemInfoDetailPanel[0].fc, 1);
        return;
    case 2:
        if (gItemInfoDetailPanel[0].f0 != 4) return;
        if (Pad_GetPressed() & 0x20) {
            ItemInfo_PreviousAbilityPage();
            return;
        }
        if ((Pad_GetPressed() & 0x10) == 0) return;
        ItemInfo_NextAbilityPage();
        return;
    case 3:
        gItemInfoDetailPanel[0].fc = gItemInfoDetailPanel[0].fc + gItemInfoDetailPanel[0].f12;
        gItemInfoState[0].f34 = 1;
        m = gItemInfoDetailPanel[0].f10;
        if (gItemInfoDetailPanel[0].fc >= m) {
            gItemInfoDetailPanel[0].fc = m;
            ItemInfo_ClearDetailContent();
            ItemInfo_InitDetailPanel();
        } else {
            if (gItemInfoStatComparison == 2) gItemInfoStatComparison = 0;
        }
        Bg_SetSubScroll(3, 0x7e - gItemInfoDetailPanel[0].fc, 1);
        return;
    case 4:
        one = 1;
        gItemInfoDetailPanel[0].fc = gItemInfoDetailPanel[0].fc + gItemInfoDetailPanel[0].f12;
        gItemInfoState[0].f34 = one;
        m = gItemInfoDetailPanel[0].f10;
        if (gItemInfoDetailPanel[0].fc >= m + gItemInfoDetailPanel[0].f12) {
            gItemInfoDetailPanel[0].fc = m;
            ItemInfo_ClearDetailContent();
            gItemInfoDetailPanel[0].f0 = 0;
            gItemInfoDetailPanel[0].f8 = 0;
            ItemInfo_RequestDetailView(gItemInfoDetailPanel[0].f4);
        } else {
            if (gItemInfoStatComparison == 2 && gItemInfoDetailPanel[0].f4 != 2) gItemInfoStatComparison = 0;
        }
        Bg_SetSubScroll(3, 0x7e - gItemInfoDetailPanel[0].fc, 1);
        return;
    }
}
