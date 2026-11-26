#include "types.h"

typedef struct { u32 pad[2]; u32 pad2 : 22; u32 f : 1; u32 pad4 : 9; s16 x; s16 y; } B;

extern B *UiElement_FindById(void *p, u32 i);
extern void UiText_SetMessage(B *b, u32 id, u32 z);
extern u32 func_020f5ff8(u32 a);
extern void func_ov007_02136964(B *b, u32 a);

u32 MenuWidget_DrawIndexedMessageImageRow(u8 *p, void *l, u32 unused, u32 idx)
{
    u32 v = *(u8 *)(idx + *(u32 *)(p + 0x90));
    B *a = UiElement_FindById(l, 5);
    B *b;
    B *c;
    UiText_SetMessage(a, (u16)(v + 0x2710), 0);
    b = UiElement_FindById(l, 0x15);
    a->x = b->x;
    a->y = b->y;
    c = UiElement_FindById(l, 0x17);
    { u32 q; switch (func_020f5ff8(v)) { default: q = 0; break; case 0: q = 1; } c->f = q; }
    b = UiElement_FindById(l, 0x16);
    b->f = 1;
    func_ov007_02136964(b, v);
    return 1;
}
