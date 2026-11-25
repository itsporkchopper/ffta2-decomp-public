#include "types.h"

typedef struct { u32 f28_0 : 1; u32 f28_1 : 1; u32 f28_2 : 1; u32 f28_3 : 1; u32 f28_4 : 1; u32 f28_5 : 1; u32 f28_6 : 1; u32 f28_7 : 1; u32 f28_8 : 1; u32 f28_9 : 1; } A;
typedef struct { u8 pad[0x2c]; u16 h2c; } H8;
typedef struct { u8 pad[4]; u16 h4; } H4;
typedef struct { H4 *f8; } Dummy;
typedef struct {
    u32 f0;
    u32 pad4;
    H8 *f8;
    u16 h0c;
    u8 pad0e;
    u8 pad0f[0x2];
} Pd;
typedef struct { u8 pad[0x2e]; u16 h2e; u8 pad30[4]; u8 b34; u8 b35; u8 pad36[2]; u32 f38; } W;
typedef struct { u8 pad[0x64]; u16 h64; u16 h66; } El;
typedef struct { u32 f0; u32 f4; } G;
typedef struct {
    u32 f0;
    u32 pad4;
    H4 *f8;
    u8 pad_c[0x12];
    u8 pad_1e[2];
    u16 h20;
    u8 b22;
    u8 pad23;
    s16 h24;
    u8 pad26[2];
    A a28;
} Z_;
typedef struct { W *f0; u8 pad[0x118]; u32 f11c; u8 pad2[0x100]; Z_ *f220; } Y;
typedef struct Cb_ { u32 f0; u32 f4; Y *f8; void (*fc)(u32); } Cb;
typedef struct { Cb *f0; u8 pad4[4]; H8 *f8; u8 padc[2]; u8 nib : 4; u8 hi : 4; u8 pad0f[0x101]; u32 f110; } P;
typedef struct { u8 pad[8]; u8 pad2[0x200]; u32 f208; u8 pad3[0xc4]; P *f2d0; } S;

extern const char data_0211c940[], data_0211c948[], data_0211c94c[], data_0211c954[], data_0211c958[], data_0211c960[], data_0211c964[];
extern s32 ScriptVm_ReadArguments();
extern u8 *Battle_GetContext(void);
extern void BattleVisual_PresentUnitActionStep(Z_ *a, u32 b, u32 c, u32 d);
extern u32 Unit_GetProperty(u32 a, u32 b);
extern u32 func_0207eb6c(S *s, W *w);
extern u32 BattleVisual_IsItemEffectSequenceWaitComplete(u32 a);
extern u32 func_0207b998(W *w);
extern El *func_0207b9f0(H8 *a, u32 b);
extern u32 *BattleVisual_FindItemEffectResourceEntry(u32 a, u32 b);
extern s32 func_02048b6c(u32 a);
extern s32 func_02048b24(u32 a);
extern s32 func_02048b88(u32 a);
extern s32 func_02048b50(u32 a);
extern s32 func_02048a3c(u32 a);
extern void func_02024750(u32 a, u32 b, u32 c, u8 *d, u32 e, u32 f);
extern void UnitActor_QueueAnimationByUnit(u32 a, u32 b, u32 c, u32 d, u32 e);
extern s32 UnitActor_IsQueueEmptyByUnit(u8 *a, u32 b);
extern s32 BattleScript_DispatchNative(S *s, u32 m);

s32 BattleScript_DispatchActionVisualNative(S *self, u32 msg)
{
    Y *y;
    P *p;
    p = self->f2d0;
    y = p->f0->f8;
    switch (msg) {
    case 0x72d: goto L72d;
    case 0x753: goto L753;
    case 0x759: goto L759;
    case 0x76f: goto L76f;
    case 0x770: goto L770;
    case 0x771: goto L771;
    case 0x772: goto L772;
    case 0x773: goto L773;
    case 0x774: goto L774;
    case 0x775: goto L775;
    case 0x776: goto L776;
    case 0x777: goto L777;
    case 0x787: goto L787;
    case 0x78e: goto L78e;
    case 0x778: goto Ldef;
    }
    goto Ldef;
    L753:;
        p->nib = (u8)y->f220->h24;
        goto Ldef;
    L759:; {
        s32 b, a, c;
        u8 x, z;
        ScriptVm_ReadArguments(self, data_0211c940, &b, &a, &c);
        if (a == 0) x = 0; else x = Unit_GetProperty(a, 2);
        if (b == 0) z = 0; else z = Unit_GetProperty(b, 2);
        BattleVisual_PresentUnitActionStep(y->f220, z, x, c);
        return 2;
    }
    L771:;
        self->f208 = (p->f8->h2c & 8) != 0;
        return 2;
    L76f:;
        if (p->f110 == 0) {
            self->f208 = BattleVisual_IsItemEffectSequenceWaitComplete(y->f11c);
            return 2;
        }
        goto Ldef;
    L772:; {
        u32 v = y->f0->b35;
        u32 f = 1;
        if (v != 8 && v != 1) f = 0;
        self->f208 = f;
        return 2;
    }
    L72d:;
        self->f208 = func_0207eb6c(self, y->f0);
        if (self->f208 != 0) return 2;
        goto Ldef;
    L773:; {
        s32 a;
        ScriptVm_ReadArguments(self, data_0211c948, &a);
        y->f220->b22 = a;
        if (a != 0) {
            El *l = (El *)func_0207b998(y->f0);
            if (l == 0) {
                y->f220->h20 = y->f0->h2e;
            } else {
                y->f220->h20 = ((El *)((u8 *)l + a * 0x38))->h66;
            }
        } else {
            y->f220->h20 = y->f0->h2e;
        }
        return 2;
    }
    L770:;
    {
        u32 *r;
        s32 b, a, c;
        if (p->f110 != 0) goto Ldef;
        r = BattleVisual_FindItemEffectResourceEntry(y->f220->h20, y->f11c);
        if (r != 0) {
            ScriptVm_ReadArguments(self, data_0211c94c, &b, &a, &c);
            if ((u32)(c - 1) <= 2) {
                if (func_02048b6c(y->f220->h20) != 0) return 2;
                if (func_02048b24(y->f220->h20) != 0) return 2;
                if (func_02048b88(y->f220->h20) != 0) return 2;
                if (func_02048b50(y->f220->h20) != 0) return 2;
                if (func_02048a3c(y->f220->h20) != 0) return 2;
            }
            {
                u8 x = Unit_GetProperty(b, 2);
                u8 w = Unit_GetProperty(a, 2);
                func_02024750(r[0], c, x, &w, 1, 0);
            }
        }
        return 2;
    }
    L774:;
    {
        Z_ *z = y->f220;
        u32 h = z->f8->h4;
        W *w;
        u32 fl;
        switch (h < 0xff) {
        default:
            w = y->f0;
            if (z->a28.f28_1 && z->h20 != 0) fl = 0x40; else fl = 0;
            UnitActor_QueueAnimationByUnit(w->f38, h, w->b34, (u8)fl, 0);
            goto wt;
            body:
            p->f0->fc(1);
            wt:
            if (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, y->f0->f38) == 0) goto body;
            break;
        case 0:
            break;
        }
        return 2;
    }
    L775:; {
        s32 a;
        ScriptVm_ReadArguments(self, data_0211c954, &a);
        y->f220->a28.f28_5 = a;
        y->f220->a28.f28_6 = 0;
        return 2;
    }
    L776:;
        self->f208 = y->f220->a28.f28_6;
        return 2;
    L777:; {
        s32 b, a;
        El *l;
        ScriptVm_ReadArguments(self, data_0211c958, &b, &a);
        l = func_0207b9f0(p->f8, b);
        if (l == 0) {
            self->f208 = 0;
        } else {
            self->f208 = 0;
            if (((El *)((u8 *)l + a * 0x38))->h64 & 6) {
                self->f208 = 1;
                goto Ldef;
            }
        }
        return 2;
    }
    L787:; {
        s32 a;
        ScriptVm_ReadArguments(self, data_0211c960, &a);
        y->f220->a28.f28_8 = (a == 0);
        return 2;
    }
    L78e:; {
        s32 a;
        ScriptVm_ReadArguments(self, data_0211c964, &a);
        y->f220->a28.f28_9 = (a == 0);
        return 2;
    }
    Ldef:
    return BattleScript_DispatchNative(self, msg);
}
