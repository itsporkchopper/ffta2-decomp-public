#include "types.h"

typedef struct { u32 a, b, c; } T12;
typedef struct {
    u32 f0, f4, f8; u8 *fc; T12 t10; T12 t1c; u16 f28; u8 f2a; u8 p0[5]; u8 f30; u8 p1; u16 f32, f34; u8 p2[0x44 - 0x36];
} E;
typedef struct {
    u8 p0[0x30]; E e[4]; u8 p1[0x140 - 0x30 - 4 * 0x44]; s16 f140; u8 p2[0x144 - 0x142]; u32 f144; u8 p3[4]; u32 f14c; u32 f150;
} O;
typedef struct {
    u8 p0[0x5fa0]; u8 *g; u8 p1[0x5fc0 - 0x5fa4]; void (*fc0)(u32); void (*fc4)(u32);
} A;

extern void SpriteResource_FreeGraphicsRequests(u32 v);
extern u32 List_Remove(u32 a, u8 *b);
extern void Mem_Free(void *p);
extern u32 SpriteAnim_ArePaletteUpdatesEnabled(O *c);
extern void SpriteAnim_SetPaletteUpdatesEnabled(O *b, u32 v);

#pragma opt_strength_reduction off
void SpriteAnim_TransferRenderState(A *a, O *b, O *c)
{
    E *pb;
    E *pc;
    s32 i;
    if (c->f144 & 0x100000) return;
    if (b->f144 & 0x100000) return;
    if (b == c) return;
    b->f150 = c->f150;
    c->f150 = 0;
    pc = c->e;
    pb = b->e;
    i = 0;
    goto cond;
body:
    {
        E *r7 = &pb[i];
        E *r8 = &pc[i];
        if (r7->t10.b != 0) {
            a->fc0(r7->t10.a);
            r7->t10.b = 0;
        }
        if (r7->t1c.b != 0) {
            a->fc4(r7->t1c.a);
            r7->t1c.b = 0;
        }
        if (i < b->f140) {
            r7->t10 = r8->t10;
            r7->t1c = r8->t1c;
            r8->t10.b = 0;
            r8->t1c.b = 0;
            r7->f4 = r8->f4;
            r7->f8 = r8->f8;
            r7->f0 = r8->f0;
        } else {
            if (r8->t10.b != 0) {
                a->fc0(r8->t10.a);
                r8->t10.b = 0;
            }
            if (r8->t1c.b != 0) {
                a->fc4(r8->t1c.a);
                r8->t1c.b = 0;
            }
            r8->f4 = 0;
            r8->f8 = 0;
        }
        r8->f28 = 0xffff;
        r8->f2a = 0xff;
        r7->f28 = 0xffff;
        r7->f2a = 0xff;
        r7->f34 = 0;
        r7->f32 = 0;
        r7->f30 = 0;
        if (r8->fc != 0) {
            SpriteResource_FreeGraphicsRequests(*(u32 *)(r8->fc + 0x18));
            *(u32 *)(a->g + 0x3dd0) = List_Remove(*(u32 *)(a->g + 0x3dd0), r8->fc);
            Mem_Free(r8->fc);
            r8->fc = 0;
        }
        i++;
    }
cond:
    if (i < c->f140) goto body;
    b->f14c = c->f14c;
    SpriteAnim_SetPaletteUpdatesEnabled(b, SpriteAnim_ArePaletteUpdatesEnabled(c));
    c->f144 = c->f144 & ~1;
    b->f144 = b->f144 & ~0x1080;
}
