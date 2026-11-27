#include "types.h"
#pragma opt_propagation off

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

#define pk(hi, lo) ((u16)(s16)((lo) >> 8) | ((u32)(u16)(s16)((hi) >> 8) << 16))

typedef struct { u8 pad[8]; u32 f8; } Q;
extern Pool *gGraphicsCommandContext;
extern Blk gGraphicsCommandTemplateHeader;
extern u32 gGraphicsCommandTrailer[];
typedef struct { u32 w[4]; } L4;
extern L4 gGraphicsOrthographicQuadDepthOffsets;
extern u8 gGraphicsOffsetQuadProjectionMatrix[];
extern u8 gGraphicsCenteredQuadProjectionMatrix[];
extern u8 gGraphicsQuadViewMatrix[];
extern u32 Graphics_AdvancePolygonId(void);
extern BOOL DualScreen3D_IsEnabled(void);
extern BOOL DualScreen3D_GetSwapParity(void);
extern void G3_LoadMtx44(void *);
extern void G3_LoadMtx43(void *);
extern void G3_MultTransMtx33(u32, Q *);
extern void *Graphics_GetProjectionMatrixStorage(void);
extern u32 G3X_GetClipMtx(void *);
extern void Graphics_AppendTypedCommandRecord(void *, u32, u32, u32);

void Graphics_QueueOrthographicTexturedQuad(Src *p, u32 a1, Q *q, s32 v, s16 w0, u16 w1, s32 *a4, u32 idx)
{
    L4 L;
    Cmd *r4;
    s16 x;
    s16 w;
    L = gGraphicsOrthographicQuadDepthOffsets;
    r4 = (Cmd *)gGraphicsCommandContext->f8;
    gGraphicsCommandContext->f8 = (u32)r4 + 0xa0;
    if (gGraphicsCommandContext->f8 - gGraphicsCommandContext->f0 > gGraphicsCommandContext->f4) return;
    *(Blk *)r4 = *(&gGraphicsCommandTemplateHeader);
    r4->f4 = (p->f0 << 4) | 0xc0 | (Graphics_AdvancePolygonId() << 24) | (p->b4 << 16);
    r4->f8 = (p->f28 >> 3) | (p->fc << 26) | (p->f10 << 30) | (p->f14 << 20)
           | (p->f18 << 23) | (p->f1c << 16) | (p->f20 << 18) | (p->f24 << 29);
    r4->fc = p->f30 >> (4 - (p->f2c == 2));
    *(vu32 *)0x4000444 = 0;
    *(vu32 *)0x4000440 = 0;
    if (DualScreen3D_IsEnabled() && !DualScreen3D_GetSwapParity()) G3_LoadMtx44(gGraphicsOffsetQuadProjectionMatrix);
    else G3_LoadMtx44(gGraphicsCenteredQuadProjectionMatrix);
    *(vu32 *)0x4000440 = 2;
    *(vu32 *)0x4000444 = 0;
    G3_LoadMtx43(gGraphicsQuadViewMatrix);
    q->f8 += L.w[idx];
    G3_MultTransMtx33(a1, q);
    r4->f54 = 1;
    x = (s16)((((s64)v * 0x800) + 0x800) >> 12);
    w = (s16)((((s64)w0 * 0x800) + 0x800) >> 12);
    r4->f58 = 0x22232220;
    r4->f70 = 0x22232223;
    r4->f8c = 0x23;
    r4->f5c = w1;
    r4->f60 = pk(a4[1], a4[0]);
    r4->f64 = (u16)(-x) | ((u32)(u16)w << 16);
    r4->f68 = 0;
    r4->f6c = pk(a4[4], a4[3]);
    r4->f74 = (u16)(-x) | ((u32)(u16)(-w) << 16);
    r4->f78 = 0;
    r4->f7c = pk(a4[7], a4[6]);
    r4->f80 = (u16)x | ((u32)(u16)(-w) << 16);
    r4->f84 = 0;
    r4->f88 = pk(a4[10], a4[9]);
    r4->f90 = (u16)x | ((u32)(u16)w << 16);
    r4->f94 = 0;
    *(P8 *)&r4->f98 = *(P8 *)gGraphicsCommandTrailer;
    Graphics_AppendTypedCommandRecord(r4, 0xa0, q->f8, idx);
    do { } while (G3X_GetClipMtx((u8 *)r4 + 0x14) != 0);
    *(vu32 *)0x4000448 = 1;
    *(vu32 *)0x4000440 = 0;
    G3_LoadMtx44(Graphics_GetProjectionMatrixStorage());
    *(vu32 *)0x4000440 = 2;
    *(vu32 *)0x4000448 = 1;
}
