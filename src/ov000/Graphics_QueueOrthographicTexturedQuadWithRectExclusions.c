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

typedef struct { s16 x0, y0, x1, y1; } R;
typedef struct { s16 x[4]; s16 y[4]; s32 a[4]; s32 b[4]; } Q;
typedef struct { s32 x, y, z; } V3;
typedef struct { u32 u, v, w; } Uv;

#define PK(v) ((u32)(u16)((s32)((u32)(v) << 8) >> 16) << 16)
#define PL(v) ((u32)((s32)((u32)(v) << 8) >> 16) << 16 >> 16)

static inline u32 pk(s32 hi, s32 lo)
{
    s16 h = hi >> 8;
    s16 l = lo >> 8;
    return (u16)l | ((u32)(u16)h << 16);
}
typedef struct { u32 a, b; } P8;
typedef struct { u8 pad[8]; u32 f8; } Qd;
extern Pool *gGraphicsCommandContext;
extern Blk gGraphicsCommandTemplateHeader;
extern u32 gGraphicsCommandTrailer[];
typedef struct { u32 w[4]; } L4;
extern L4 gGraphicsClippedQuadDepthOffsets;
extern u8 gGraphicsClippedQuadProjectionMatrix[];
extern u8 gGraphicsQuadViewMatrix[];
extern u32 Graphics_AdvancePolygonId(void);
extern void G3_LoadMtx44(void *);
extern void G3_LoadMtx43(void *);
extern void G3_MultTransMtx33(u32, Qd *);
extern void *Graphics_GetProjectionMatrixStorage(void);
extern u32 G3X_GetClipMtx(void *);
extern void MI_Copy64B(void *, void *);
extern void Graphics_AppendTypedCommandRecord(void *, u32, u32, u32);
extern Q *Graphics_SubtractRectsFromTexturedQuad(Q *q, R *rects, s32 n, Q *out);

#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
void Graphics_QueueOrthographicTexturedQuadWithRectExclusions(Src *p, u32 a1, Qd *q, s32 hw, s16 hh, u16 w1, Uv *uv, u32 idx, R *rects, u8 n)
{
    L4 L;
    u32 nx;
    s32 y;
    s32 x;
    u32 ny;
    V3 c[4];
    Cmd *r4;
    Q *r5;
    Cmd *r6;
    Q out[20];
    Q *end;
    Q in;
    s32 i;

    L = gGraphicsClippedQuadDepthOffsets;
    r4 = (Cmd *)gGraphicsCommandContext->f8;
    gGraphicsCommandContext->f8 = (u32)r4 + 0xa0;
    if (gGraphicsCommandContext->f8 - gGraphicsCommandContext->f0 > gGraphicsCommandContext->f4) return;
    *(vu32 *)0x4000440 = 0;
    G3_LoadMtx44(gGraphicsClippedQuadProjectionMatrix);
    *(vu32 *)0x4000440 = 2;
    *(vu32 *)0x4000444 = 0;
    G3_LoadMtx43(gGraphicsQuadViewMatrix);
    q->f8 += L.w[idx];
    G3_MultTransMtx33(a1, q);
    do { } while (G3X_GetClipMtx((u8 *)r4 + 0x14) != 0);
    *(vu32 *)0x4000448 = 1;
    *(vu32 *)0x4000440 = 0;
    G3_LoadMtx44(Graphics_GetProjectionMatrixStorage());
    *(vu32 *)0x4000440 = 2;
    x = hw >> 5;
    nx = -x;
    y = hh >> 5;
    ny = -y;
    c[0].x = nx;
    c[1].x = nx;
    c[0].y = ny;
    c[0].z = 0;
    c[1].y = y;
    c[1].z = 0;
    c[2].x = x;
    c[2].y = y;
    c[2].z = 0;
    c[3].x = x;
    c[3].y = ny;
    c[3].z = 0;
    i = 0;
    goto lc;
lb:
    in.x[i] = c[i].x;
    in.y[i] = c[i].y;
    in.a[i] = uv[i].u;
    in.b[i] = uv[i].v;
    i++;
lc:
    if (i < 4) goto lb;
    r5 = out;
    end = Graphics_SubtractRectsFromTexturedQuad(&in, rects, n, r5);
    goto wc;
wb:
    {
        r6 = (Cmd *)gGraphicsCommandContext->f8;
        gGraphicsCommandContext->f8 = (u32)r6 + 0xa0;
        if (gGraphicsCommandContext->f8 - gGraphicsCommandContext->f0 > gGraphicsCommandContext->f4) return;
        *(Blk *)r6 = *(&gGraphicsCommandTemplateHeader);
        r6->f4 = (p->f0 << 4) | 0xc0 | (Graphics_AdvancePolygonId() << 24) | (p->b4 << 16);
        r6->f8 = (p->f28 >> 3) | (p->fc << 26) | (p->f10 << 30) | (p->f14 << 20)
               | (p->f18 << 23) | (p->f1c << 16) | (p->f20 << 18) | (p->f24 << 29);
        r6->fc = p->f30 >> (4 - (p->f2c == 2));
        MI_Copy64B((u8 *)r4 + 0x14, (u8 *)r6 + 0x14);
        r6->f54 = 1;
        r6->f58 = 0x22232220;
        r6->f70 = 0x22232223;
        r6->f8c = 0x23;
        r6->f5c = w1;
        r6->f60 = pk(r5->b[0], r5->a[0]);
        r6->f64 = (u16)r5->x[0] | ((u32)(u16)r5->y[0] << 16);
        r6->f68 = 0;
        r6->f6c = pk(r5->b[1], r5->a[1]);
        r6->f74 = (u16)r5->x[1] | ((u32)(u16)r5->y[1] << 16);
        r6->f78 = 0;
        r6->f7c = pk(r5->b[2], r5->a[2]);
        r6->f80 = (u16)r5->x[2] | ((u32)(u16)r5->y[2] << 16);
        r6->f84 = 0;
        r6->f88 = pk(r5->b[3], r5->a[3]);
        r6->f90 = (u16)r5->x[3] | ((u32)(u16)r5->y[3] << 16);
        r6->f94 = 0;
        *(P8 *)&r6->f98 = *(P8 *)gGraphicsCommandTrailer;
        Graphics_AppendTypedCommandRecord(r6, 0xa0, q->f8, idx);
        r5++;
    }
wc:
    if (r5 != end) goto wb;
}
