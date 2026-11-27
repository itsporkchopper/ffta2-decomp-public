#include "types.h"

typedef struct {
    s16 x;
    s16 y;
    u8 f4;
    u8 pad5;
    u8 f6;
    u8 f7;
    u8 f8;
    u8 pad9;
    u8 fa;
    u8 fb;
    u8 fc;
    u8 fd;
    u16 fe;
} It;

typedef struct {
    u8 f0;
    u8 pad1[3];
    It *f4;
} T;

typedef struct {
    u8 pad[0x14];
    T *f14;
} Q;

typedef struct {
    u8 pad[0x150];
    u8 f150;
    u8 f151;
    u8 pad2[6];
    Q *f158;
} P;

typedef struct {
    u8 f0;
    u8 pad1[7];
    u32 f8;
    u8 pad2[4];
    P *f10;
    u8 pad3[0xf8 - 0x14];
    u32 ff8;
    u8 padfc[4];
    s32 f100;
    s32 f104;
    u8 pad4[0x1f8 - 0x108];
    s32 f1f8;
    s32 f1fc;
    u8 pad5[0x208 - 0x200];
    T *f208;
    u8 pad6[4];
    s32 f210;
    s32 f214;
} S;

typedef struct { u32 a; u16 b; } Oam;

extern u32 gEfxOamSpriteDrawingEnabled;
extern const s16 gFxSinCosFirstQuadrantView[];
extern s32 DualScreen3D_IsEnabled(void);
extern s32 DualScreen3D_GetSwapParity(void);
extern void DualScreen3D_SetHBlankLayerSplitMode(s32 a);
extern s32 Map_IsLoaded(void);
extern void Map_GetViewPosition(s16 *a, s16 *b);
extern void G2x_SetBlendAlpha_(u32 a, s32 b, s32 c, s32 d, s32 e);
extern u32 Oam_PackShapeAndSize(u32 a, u32 b);
extern u32 Oam_PackTransformFlags(u32 a, u32 b, u32 c, u32 d);
extern void Oam_AppendEffectEntry(Oam *o);
extern void Oam_SetEffectAffineParameters(s32 *m);
extern s32 FX_Div(s32 a, s32 b);

#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
void EfxElement_DrawOamSprites(S *o)
{
    s32 m[4];
    Oam oam;
    s16 tx, ty;
    P *p;
    Q *q;
    T *t;
    s16 ox, oy;
    s16 ax, ay;
    s32 i;

    if (o->f0 == 0) {
        return;
    }
    p = o->f10;
    if (p->f150 == 0 || p->f151 == 0) {
        return;
    }
    if (gEfxOamSpriteDrawingEnabled == 0) {
        return;
    }
    ox = (o->f1f8 * 100) / 4096;
    oy = (-o->f1fc * 100) / 4096;
    ax = 0;
    ay = 0;
    q = p->f158;
    if (o->f8 != 0) {
        if (DualScreen3D_IsEnabled() == 0) {
            tx = 0;
            ty = 0;
            if (Map_IsLoaded() != 0) {
                Map_GetViewPosition(&tx, &ty);
            }
            ax = (s16)-tx;
            ay = (s16)-ty;
        } else {
            ax = 0x80;
            ay = 0x60;
        }
    }
    G2x_SetBlendAlpha_(0x4000050, 0, 9, o->f210, o->f214);
    t = o->f208;
    if (t == 0) {
        t = q->f14;
    }
    i = 0;
    goto cond;
body:
    {
        It *it = &t->f4[i];
        u32 a6;
        u32 a7;
        s32 dx;
        s32 dy;
        s32 x, y;
        a6 = Oam_PackShapeAndSize(it->fb, it->fc);
        a7 = Oam_PackTransformFlags(it->f4, it->f6, it->f7, it->f8);
        dx = 0;
        dy = 0;
        if (t->f0 == 4 && a6 == 0xc0000000) {
            s32 hx, hy;
            switch (i) {
            case 0:
                dx = (s16)(((0x1000 - o->f100) << 5) >> 12);
                dy = (s16)(((0x1000 - o->f104) << 5) >> 12);
                break;
            case 1:
                dx = (s16)((-((0x1000 - o->f100) << 5)) >> 12);
                dy = (s16)(((0x1000 - o->f104) << 5) >> 12);
                break;
            case 2:
                dx = (s16)(((0x1000 - o->f100) << 5) >> 12);
                dy = (s16)((-((0x1000 - o->f104) << 5)) >> 12);
                break;
            case 3:
                dx = (s16)((-((0x1000 - o->f100) << 5)) >> 12);
                dy = (s16)((-((0x1000 - o->f104) << 5)) >> 12);
                break;
            }
        }
        x = ax + (dx + (it->x + ox));
        y = ay + (dy + (it->y + oy));
        if (DualScreen3D_IsEnabled() != 0) {
            if (y >= 0xc0) {
                goto next;
            }
            if (y >= 0) {
                if (DualScreen3D_GetSwapParity() == 0) {
                    goto next;
                }
                if (y >= 0x80) {
                    DualScreen3D_SetHBlankLayerSplitMode(3);
                } else {
                    DualScreen3D_SetHBlankLayerSplitMode(0);
                }
            } else if (DualScreen3D_GetSwapParity() == 0) {
                y += 0xc0;
                if (y >= 0x80) {
                    DualScreen3D_SetHBlankLayerSplitMode(1);
                } else if (y <= 0) {
                    DualScreen3D_SetHBlankLayerSplitMode(2);
                } else {
                    DualScreen3D_SetHBlankLayerSplitMode(0);
                }
            } else {
                if (y < -128) {
                    goto next;
                }
                DualScreen3D_SetHBlankLayerSplitMode(4);
            }
        }
        {
            u32 ang;
            s32 k;
            u32 fa, fe, fd;
            s32 idx;
            s32 sn, cs;
            fd = it->fd;
            fe = it->fe;
            fa = it->fa;
            switch (a7) {
            case 0x100:
            case 0x300:
                oam.a = (y & 0xff) | (fa << 13) | 0x400 | a6 | ((x & 0x1ff) << 16) | a7;
                break;
            default:
                oam.a = (y & 0xff) | (fa << 13) | 0x400 | a6 | ((x & 0x1ff) << 16) | a7;
                break;
            }
            oam.b = fe | (fd << 12);
            Oam_AppendEffectEntry(&oam);
            ang = o->ff8;
            idx = ((u16)ang) >> 4;
            k = idx * 2;
            sn = *(s16 *)((u8 *)gFxSinCosFirstQuadrantView + k * 2);
            cs = *(s16 *)((u8 *)gFxSinCosFirstQuadrantView + (k + 1) * 2);
            m[0] = FX_Div(cs, o->f100);
            m[1] = FX_Div(sn, o->f100);
            m[2] = FX_Div(-sn, o->f104);
            m[3] = FX_Div(cs, o->f104);
            Oam_SetEffectAffineParameters(m);
        }
    }
next:
    i++;
cond:
    if (i < t->f0) goto body;
}
