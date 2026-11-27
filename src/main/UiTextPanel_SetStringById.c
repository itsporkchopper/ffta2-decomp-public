#include "types.h"
typedef struct { u8 pad[0x24]; u8 sub[0x5e]; u16 h82; } P;
extern P *UiTextPanel_FindById(s32);
extern void *UiElement_FindById(void *, u32);
extern void UiText_SetString(void *, u32, u32);
void UiTextPanel_SetStringById(s32 a, u32 b)
{
    P *p = UiTextPanel_FindById(a);
    if (p == 0) return;
    p->h82 = 0xffff;
    UiText_SetString(UiElement_FindById(p->sub, 2), b, 0);
}
