#include "types.h"

extern u8 *UiElement_FindById(u8 *, s32);
extern void func_020b0458(u8 *, s32);
extern u32 Msg_GetString(u32, s32, s32);
extern u32 Text_GetNextSegment(u32);
extern void UiText_SetString(u8 *, u32, s32);

void CharaMake_UpdateMessageText(u8 *self) {
    u8 *p = *(u8 **)(self + 0x14);
    u8 *a, *b, *c;
    u32 x, y;
    if (p == 0) return;
    a = UiElement_FindById(p + 0x24, 0xc);
    *(u32 *)(a + 8) &= ~0x400000;
    b = UiElement_FindById(p + 0x24, 0xd);
    *(u32 *)(b + 8) &= ~0x400000;
    c = UiElement_FindById(p + 0x24, 0xe);
    *(u32 *)(c + 8) &= ~0x400000;
    func_020b0458(a, 8);
    func_020b0458(b, 8);
    func_020b0458(c, 8);
    y = 0;
    if (((u16 *)(self + 0x1c))[self[0x27]] == 0xffff) return;
    x = Msg_GetString(((u16 *)(self + 0x1c))[self[0x27]], 0, 0);
    if (x != 0) y = Text_GetNextSegment(x);
    if (x != 0 && y != 0) {
        UiText_SetString(b, x, 0);
        UiText_SetString(c, y, 0);
        *(u32 *)(b + 8) |= 0x400000;
        *(u32 *)(c + 8) |= 0x400000;
    } else {
        UiText_SetString(a, x, 0);
        *(u32 *)(a + 8) |= 0x400000;
    }
}
