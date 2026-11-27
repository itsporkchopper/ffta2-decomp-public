#include "types.h"

extern u32 SpriteAnim_ResolveDirectionBank(void *e, u32 b);
extern u32 SpriteAnim_GetLayerResourceIds(void *e, s32 i, u16 *a, u16 *b);
extern u32 List_FindByKey(void *l, u32 k);
extern s32 EventScript_GetNormalSpriteAnimationStepOverride(void);
extern u32 SpriteAnimLayer_Update(void *g, void *p, u32 a, u32 b, u32 c, u32 d, u32 e);

typedef struct {
    u8 pad[0x3dc0];
    void *f3dc0;
} C;

typedef struct {
    u8 pad[0x5fa0];
    C *fa0;
} G;

typedef struct {
    u8 pad[0x10];
    u32 tab[2][4];
    u8 pad2[0x140 - 0x30];
    s16 f140;
    u8 f142;
    u8 f143;
    u32 f144;
    u8 pad3[0x14c - 0x148];
    u32 f14c;
} E;

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_loop_invariants off



void SpriteAnim_Update(G *g, E *e)
{
    u32 flags = e->f144;
    u32 w;
    s32 n2;
    u32 ok2;
    u32 B;
    u32 A;
    u32 C;
    u32 ok1;
    u32 v;
    u16 x, y;
    u32 key;
    u32 res;

    w = SpriteAnim_ResolveDirectionBank(e, e->f143);
    if ((e->f144 & 0x1000) == 0) {
        B = A = 0;
        ok1 = 1;
        goto lc;
    lb:
        v = e->tab[w][B];
        if (v == 0xffffffff) goto lnext;
        if (v == 0) {
            SpriteAnim_GetLayerResourceIds(e, A, &x, &y);
            if ((s32)B > 0 && (e->f144 & 0x20000000)) {
                key = ((y << 8) | ((w & 3) << 4) | 1) | (x << 16);
            } else {
                key = (B | ((y << 8) | ((w & 3) << 4))) | (x << 16);
            }
            e->tab[w][B] = (u32)List_FindByKey(g->fa0->f3dc0, key);
            v = e->tab[w][B];
            if (v == 0) ok1 = 0;
        }
        if (v != 0) {
            u8 *p = (u8 *)e + A * 0x44;
            *(u32 *)(p + 0x30) = v;
            *(u16 *)(p + 0x58) = 0xffff;
            p[0x5a] = 0xff;
        }
        A++;
    lnext:
        B++;
    lc:
        if (B < 4) goto lb;
        if (ok1 == 0) return;
        e->f144 = (e->f144 | 0x1000) & ~0x10000000;
    }
    if ((e->f144 & 1) == 0) return;
    if (EventScript_GetNormalSpriteAnimationStepOverride() == 0 && (e->f144 & 0x18000000) == 0x18000000) {
        goto done;
    }
    n2 = e->f140;
    ok2 = 1;
    if (n2 < 2) ok2 = 1;
    B = 0;
    goto kc;
kb:
    C = flags;
    if (B != 0) C = C & ~0x20000;
    A = ((e->f144 & 0xc000000) == 0x4000000) ? 1 : 0;
    if (EventScript_GetNormalSpriteAnimationStepOverride() != 0) A = 0;
again:
    res = SpriteAnimLayer_Update(g, (u8 *)e + 0x30 + B * 0x44, (e->f144 & 0x800) ? 1 : 0, (B == 0) ? 0 : (A, 1),
                        C | ((B == 0) ? 0x10000 : 0), (B != 0) ? 0 : e->f14c, A);
    if (A != 0) {
        A = 0;
        goto again;
    }
    if (B == 0 && (res & 1)) {
        e->f144 |= 0x100;
        e->f142 = e->f143;
    }
    if ((res & 2) == 0) ok2 = 0;
    B++;
kc:
    if ((s32)B < e->f140) goto kb;
    if (ok2 != 0) e->f144 |= 0x80;
done:
    e->f144 ^= 0x10000000;
}
