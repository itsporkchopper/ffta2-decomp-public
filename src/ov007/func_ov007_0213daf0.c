#include "types.h"
extern void MenuWidget_ConfigureCompositeMenu(u8 *a, u32 b, u32 c);
extern void MenuWidget_SetContentPanelVariant(u32 a, u32 b, u32 c);
extern void func_ov007_021391fc(u32 a);
u32 func_ov007_0213daf0(u8 *a, u32 b, u32 c, u8 *d)
{
    if (a == 0) return 0;
    if (a[0x7c] != 4) return 0;
    if (d != 0) d[1] = 0;
    MenuWidget_ConfigureCompositeMenu(a, b, c);
    if (*(u32 *)(a + 0xe8) != 0) {
        MenuWidget_SetContentPanelVariant(*(u32 *)(a + 0xe8), b, c);
        func_ov007_021391fc(*(u32 *)(a + 0xe8));
    }
    *(u32 *)(a + 0xfc) |= 2;
    return 1;
}
