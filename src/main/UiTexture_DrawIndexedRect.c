#include "types.h"
typedef struct { u16 h0, h2, h4, h6; } P;
typedef struct { s32 f0; s32 f4; u16 f8; u16 fa; u16 fc; u16 fe; u16 f10; u16 f12; u16 f14; u16 f16; u16 f18; u8 f1a; u8 f1b; u8 f1c; u8 f1d; } S;
extern void MI_CpuFill8(void *, s32, s32);
extern void UiTexture_DrawTexturedQuad(s32, S *, s32, s32);
extern P *UiTexture_GetRect(s32, s32);
void UiTexture_DrawIndexedRect(s32 a, s32 b, u8 c, u16 d, s16 e, s32 f, u8 g, s32 h) {
    S s;
    P *t;
    u16 x, y;
    t = UiTexture_GetRect(a, b);
    if (t == 0) {
        return;
    }
    x = t ? t->h4 : (u16)0;
    y = t ? t->h6 : (u16)0;
    MI_CpuFill8(&s, 0, 0x20);
    s.f1b = 0x1f;
    s.f1c = 0x1f;
    s.f18 = 0x7fff;
    s.f10 = t ? t->h0 : 0;
    s.f12 = t ? t->h2 : 0;
    s.f14 = x;
    s.f16 = y;
    s.fc = x;
    s.fe = y;
    s.f8 = d;
    s.fa = e;
    s.f4 = f;
    s.f1a = g;
    s.f1d = c;
    UiTexture_DrawTexturedQuad(a, &s, h, 1);
}
