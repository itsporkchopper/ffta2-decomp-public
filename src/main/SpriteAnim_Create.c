#include "types.h"

extern u8 *SpriteAnim_FindFree(void *g);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern s32 SpriteResource_GetAnimationTableStride(void *p);
extern BOOL SpriteResource_HasAnimationLayer(void *c, u32 a, u32 b, s32 i, s32 j);
extern void SpriteAnim_SetDirection(void *e, s32 v);
extern void SpriteResource_RequestAnimation(void *c, u32 a, u32 b, u32 c3, u32 d);

typedef struct {
    u8 pad[0x3dd4];
    void *f3dd4;
} C;

typedef struct {
    u8 pad[0x5fa0];
    C *fa0;
} G;

typedef struct {
    u8 b[0x44];
} E4;

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
u8 *SpriteAnim_Create(G *g, u32 a, u32 b, u32 c, u32 d)
{
    u8 *e;
    u32 i;
    u8 *row;
    u32 j;

    e = SpriteAnim_FindFree(g);
    MI_CpuFill8(e, 0, 0x154);
    *(u32 *)(e + 0x144) = 0x8001;
    *(u16 *)(e + 0x148) = a;
    *(u16 *)(e + 0x14a) = b;
    *(u32 *)(e + 0xc) = b | (a << 16);
    *(u32 *)(e + 8) = *(u32 *)(e + 8) + 1;
    SpriteResource_GetAnimationTableStride(g->fa0->f3dd4);
    i = 0;
    goto co;
bo:
    j = 0;
    row = e + i * 0x10;
    goto ci;
bi:
    if (SpriteResource_HasAnimationLayer(g->fa0, a, b, i, j)) {
        *(s32 *)(row + j * 4 + 0x10) = 0;
    } else {
        *(s32 *)(row + j * 4 + 0x10) = -1;
    }
    j++;
ci:
    if (j < 4) goto bi;
    i++;
co:
    if (i < 2) goto bo;
    i = 0;
    goto ko;
kb:
    {
        u8 *p = e + i * 0x44;
        *(u16 *)(p + 0x58) = 0xffff;
        p[0x5a] = 0xff;
        p[0x5b] = 0;
        *(u16 *)(p + 0x5c) = 0xffff;
        p[0x60] = 0;
        p[0x61] = 0;
        *(u16 *)(p + 0x62) = 0;
        *(u16 *)(p + 0x64) = 0;
    }
    i++;
ko:
    if (i < 4) goto kb;
    SpriteAnim_SetDirection(e, 0);
    SpriteResource_RequestAnimation(g->fa0, a, b, c, d);
    return e;
}
