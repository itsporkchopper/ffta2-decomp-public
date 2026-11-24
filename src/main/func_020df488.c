#include "types.h"

extern s32 UiElement_FindById(void *p, s32 n);
extern s32 Unit_GetProperty(s32 o, s32 n);
extern void func_020afc78(s32 a, s32 b, s32 c);
extern void func_020b020c(s32 a, u32 b, s32 c);

void func_020df488(u8 *self)
{
    s32 h;
    u16 v;

    h = UiElement_FindById(self + 0x24, 8);
    func_020afc78(h, 0, Unit_GetProperty(*(s32 *)(self + 0x80), 0xe));
    h = UiElement_FindById(self + 0x24, 0xb);
    v = Unit_GetProperty(*(s32 *)(self + 0x80), 9);
    func_020b020c(h, v, 0);
    h = UiElement_FindById(self + 0x24, 0xc);
    v = Unit_GetProperty(*(s32 *)(self + 0x80), 6) + 0x3e8;
    func_020b020c(h, v, 0);
}
