#include "types.h"

typedef struct G {
    u8 pad0[8];
    s32 f8;
    s32 fc;
    s32 f10;
    s32 f14;
    u8 pad1[0x2d0 - 0x18];
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
} G;

typedef struct A {
    u32 flags;
    u32 mode;
    u8 vol;
    u8 p9;
    u16 fa;
    u8 fc;
} A;

extern G gGraphicsCurrentScreenFadeValues;
extern s32 Graphics_CalculateFadeStep(s32 a, s32 b);

s32 Graphics_ConfigureScreenFadeFromDescriptor(A *a)
{
    u32 v = a->vol;
    if (v > 100) {
        v = 100;
    }
    a->vol = v;
    if (a->flags & 1) {
        if (gGraphicsCurrentScreenFadeValues.b1 == 0) {
            switch (a->mode) {
            case 1:
            case 2:
                gGraphicsCurrentScreenFadeValues.f8 = ((a->vol - 100) << 16) / 100;
                break;
            case 3:
            case 4:
                gGraphicsCurrentScreenFadeValues.f8 = (a->vol << 16) / 100;
                break;
            }
            gGraphicsCurrentScreenFadeValues.f10 = Graphics_CalculateFadeStep(1, a->fa);
            gGraphicsCurrentScreenFadeValues.b0 = a->fc;
            if (a->mode == 1 || a->mode == 4) {
                if (gGraphicsCurrentScreenFadeValues.f10 < 0) {
                    goto n1;
                }
            }
            if (a->mode == 2) { if (a == 0) goto n1; goto n1; }
n1:
            ;
        } else {
            gGraphicsCurrentScreenFadeValues.b1 = 0;
        }
    }
    if (a->flags & 2) {
        if (gGraphicsCurrentScreenFadeValues.b2 == 0) {
            switch (a->mode) {
            case 1:
            case 2:
                gGraphicsCurrentScreenFadeValues.fc = ((a->vol - 100) << 16) / 100;
                break;
            case 3:
            case 4:
                gGraphicsCurrentScreenFadeValues.fc = (a->vol << 16) / 100;
                break;
            }
            gGraphicsCurrentScreenFadeValues.f14 = Graphics_CalculateFadeStep(2, a->fa);
            if (a->mode == 1 || a->mode == 4) {
                if (gGraphicsCurrentScreenFadeValues.f14 < 0) {
                    goto n2;
                }
            }
            if (a->mode == 2) { if (a == 0) goto n2; goto n2; }
n2:
            ;
        } else {
            gGraphicsCurrentScreenFadeValues.b2 = 0;
        }
    }
    return 1;
}
