#include "types.h"

typedef struct {
    u8 pad[0x14];
    u32 f14;
} Q;

typedef struct {
    u8 pad[0x152];
    u8 f152;
    u8 pad2[5];
    Q *f158;
} P;

typedef struct {
    u8 pad[0x10];
    P *f10;
    u8 pad2[0x1f8 - 0x14];
    u8 pad3[0x10];
    u32 f208;
    u32 f20c;
    u32 f210;
    u32 f214;
} S;

extern s32 EfxElement_InitializeCommonState(void);
extern void EfxElement_UpdateOamSpriteCurves(S *s);
extern s32 DualScreen3D_IsEnabled(void);
extern void Graphics_SetHBlankEffectsEnabled(s32 a);

s32 EfxElement_InitializeOamSprites(S *s)
{
    P *p;
    if (EfxElement_InitializeCommonState() == 0) {
        return 0;
    }
    p = s->f10;
    if (p->f158 == 0 || p->f152 == 0) {
        return 0;
    }
    s->f208 = p->f158->f14 + (p->f152 - 1) * 8;
    s->f210 = 0;
    s->f214 = 0;
    EfxElement_UpdateOamSpriteCurves(s);
    if (DualScreen3D_IsEnabled() != 0) {
        Graphics_SetHBlankEffectsEnabled(1);
    }
    return 1;
}
