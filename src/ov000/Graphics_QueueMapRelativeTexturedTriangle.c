#include "types.h"

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
} Pool;

typedef struct {
    u32 w[22];
} Blk;

typedef struct {
    u32 f0;
    u8 b4;
    u8 pad5[3];
    u32 f8;
    u32 fc;
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1c;
    u32 f20;
    u32 f24;
    u32 f28;
    u32 f2c;
    u32 f30;
} Src;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u32 pad14[(0x44 - 0x14) / 4];
    s32 f44;
    s32 f48;
    s32 f4c;
    u32 pad50;
    u32 f54;
    u32 f58;
    u32 f5c;
    u32 f60;
    u32 f64;
    u32 f68;
    u32 f6c;
    u32 f70;
    u32 f74;
    u32 f78;
    u32 f7c;
    u32 f80;
    u32 f84;
    u32 f88;
    u32 f8c;
    u32 f90;
    u32 f94;
    u32 f98;
    u32 f9c;
} Cmd;

typedef struct {
    u32 a;
    u32 b;
    u32 c;
} Tmp;

typedef struct { s32 x, y, z; } V3;
typedef struct { u32 a, b; } P8;

static inline u32 pk(s32 hi, s32 lo)
{
    s16 h = hi >> 8;
    s16 l = lo >> 8;
    return (u16)l | ((u32)(u16)h << 16);
}

extern Pool *gGraphicsCommandContext;
extern Blk gGraphicsCommandTemplateHeader;
extern u32 gGraphicsCommandTrailer[];
extern u32 Graphics_AdvancePolygonId(void);
extern void MTX_Copy33To44_(u32, void *);
extern void Map_GetViewPosition(s16 *, s16 *);
extern u32 DualScreen3D_IsEnabled(void);
extern double _dflt(s32);
extern void G3_MultMtx44(void *);
extern u32 G3X_GetPositionTestResult(void *, void *);
extern u32 G3X_GetClipMtx(void *);
extern void Graphics_AppendCommandRecord(void *, u32, u32);

void Graphics_QueueMapRelativeTexturedTriangle(Src *p, u32 a1, s32 *pos, u16 *a2, u16 a3, s32 *a4, u32 a5, u32 a6)
{
    Cmd *r4;
    s16 x, y;
    s32 v;
    u32 al;
    u32 q;
    Tmp t;

    r4 = (Cmd *)gGraphicsCommandContext->f8;
    gGraphicsCommandContext->f8 = (u32)r4 + 0x90;
    if (gGraphicsCommandContext->f8 - gGraphicsCommandContext->f0 > gGraphicsCommandContext->f4) return;
    *(Blk *)r4 = gGraphicsCommandTemplateHeader;
    al = a5;
    if (al == 0x20) al = Graphics_AdvancePolygonId();
    r4->f4 = (p->f0 << 4) | 0xc0 | (al << 24) | (p->b4 << 16);
    r4->f8 = (p->f28 >> 3) | (p->fc << 26) | (p->f10 << 30) | (p->f14 << 20)
           | (p->f18 << 23) | (p->f1c << 16) | (p->f20 << 18) | (p->f24 << 29);
    r4->fc = p->f30 >> (4 - (p->f2c == 2));
    MTX_Copy33To44_(a1, (u8 *)r4 + 0x14);
    Map_GetViewPosition(&x, &y);
    pos[0] = (s32)((u32)pos[0] - (u32)(((x + 0x80) * 0x1000) / 100));
    pos[1] = (s32)((u32)pos[1] + (u32)(((y + 0x60) * 0x1000) / 100));
    r4->f44 = pos[0];
    r4->f48 = pos[1];
    if (DualScreen3D_IsEnabled() != 0) {
        v = pos[2];
        if (_dflt(v) == 81920.0) goto plain;
        goto add;
    }
plain:
    r4->f4c = pos[2];
    goto done;
add:
    r4->f4c = (s32)((u32)v + 0xcccc);
done:
    *(vu32 *)0x4000444 = 0;
    G3_MultMtx44((u8 *)r4 + 0x14);
    { u32 w0 = a2[0], w1 = a2[1], w2 = a2[2];
    *(vu32 *)0x40005c4 = w0 | (w1 << 16);
    *(vu32 *)0x40005c4 = w2; }
    r4->f58 = 0x22232220;
    r4->f70 = 0x232223;
    r4->f5c = a3;
    r4->f60 = pk(a4[1], a4[0]);
    r4->f64 = a2[0] | ((u32)a2[1] << 16);
    r4->f68 = a2[2];
    r4->f6c = pk(a4[4], a4[3]);
    r4->f74 = a2[3] | ((u32)a2[4] << 16);
    r4->f78 = a2[5];
    r4->f7c = pk(a4[7], a4[6]);
    r4->f80 = a2[6] | ((u32)a2[7] << 16);
    r4->f84 = a2[8];
    *(P8 *)&r4->f88 = *(P8 *)gGraphicsCommandTrailer;
    do { } while (G3X_GetPositionTestResult(&t, &q) != 0);
    Graphics_AppendCommandRecord(r4, 0x90, t.c - a6);
    do { } while (G3X_GetClipMtx((u8 *)r4 + 0x14) != 0);
    *(vu32 *)0x4000448 = 1;
}
