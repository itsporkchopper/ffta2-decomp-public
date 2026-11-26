#include "types.h"
typedef struct {
    u32 pad0[2];
    u32 f8;
} R;
typedef struct {
    u8 pad[0x87];
    u8 f87;
    u8 pad2[0x1dc - 0x88];
    u32 f1dc;
    u32 f1e0[1];
    u8 pad3[0x2ec - 0x1e4];
    u32 f0 : 1;
    s32 f1 : 1;
    u32 f2 : 1;
    u32 f3 : 1;
    u32 f4 : 1;
    u32 f5 : 1;
    s32 f6 : 1;
    u8 pad4[0x3e4 - 0x2f0];
    u8 *p3e4;
} S;
extern R *UiElement_FindById(u32 a, u32 b);
extern void UiText_SetString(R *r, u32 a, u32 b);
u32 MenuWidget_DrawStringListRow(S *a, u32 b, u32 c, u32 d) {
    R *r;
    if (!a->f1) {
        return 0;
    }
    if (a->f87 != 0) {
        return 0;
    }
    r = UiElement_FindById(b, 0);
    UiText_SetString(r, ((u32 *)((u8 *)a + d * 4))[0x1e0 / 4], a->f1dc);
    if (a->f6) {
        r->f8 &= ~0x400000;
        *(u16 *)(a->p3e4 + 0xaa) = 0;
        *(u32 *)(a->p3e4 + 0xc4) &= ~0x80;
    }
    return 1;
}
