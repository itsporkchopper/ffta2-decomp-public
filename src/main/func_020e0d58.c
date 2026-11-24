#include "types.h"
typedef struct { u8 pad[0x24]; u8 sub[0x5e]; u16 h82; } P;
extern P *UiTextPanel_FindById(s32);
extern void *UiElement_FindById(void *, u32);
extern void func_020b02dc(void *, u32, u32);
void func_020e0d58(s32 a, u32 b)
{
    P *p = UiTextPanel_FindById(a);
    if (p == 0) return;
    p->h82 = 0xffff;
    func_020b02dc(UiElement_FindById(p->sub, 2), b, 0);
}
