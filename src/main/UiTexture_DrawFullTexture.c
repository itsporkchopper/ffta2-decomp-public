#include "types.h"
typedef struct { s32 f0; s32 f4; u16 f8; u16 fa; u16 fc; u16 fe; u16 f10; u16 f12; u16 f14; u16 f16; u16 f18; u8 f1a; u8 f1b; u8 f1c; u8 f1d; } S;
extern void MI_CpuFill8(void *, s32, s32);
extern void UiTexture_DrawTexturedQuad(u16 *, S *, s32, s32);
void UiTexture_DrawFullTexture(u16 *a, u16 b, u16 c, s32 d, s32 e, u8 f, u8 g, s32 h) {
    S s;
    u16 x;
    MI_CpuFill8(&s, 0, 0x20);
    s.f1b = 0x1f;
    s.f18 = 0x7fff;
    s.f1c = 0x1f;
    x = a[1];
    s.f14 = x;
    s.fe = s.f16 = a[2];
    s.f8 = b;
    s.fa = c;
    s.fc = x;
    s.f4 = d;
    s.f0 = e;
    s.f1a = f;
    s.f1b = g;
    UiTexture_DrawTexturedQuad(a, &s, h, 1);
}
