#include "types.h"
#pragma opt_lifetimes off

extern u32 func_0204925c(void);
extern s32 List_Count(void *n);
extern void *UnitActor_GetUnit(void *o);
extern u32 Unit_GetProperty(void *o, u32 k);
extern void UnitActor_ApplyPaletteTint(void *n, u32 x);
extern void UnitActor_UpdatePaletteEffects(void *n, s32 x);
extern u32 func_020623ec(u32 o);
extern u32 Unit_GetBattleSlotProperty(u32 o, s32 k);
extern s32 UnitActor_SwitchAnimation(void *s, void *n, u32 c, u32 d, u32 e, u32 f, u32 g);
extern s32 func_02090ae8(void);
extern s32 func_02065fcc(void *n);
extern void UnitActor_GetTilePosition(void *n, u8 *a, u8 *b);
extern s32 func_02065d80(void *t);
extern void func_020662ac(u8 *s, u32 a, u32 b, u32 c, u32 d);
extern void func_0206606c(void *n, u32 x);
extern void UnitActor_QueueCurrentAnimation(void *s, void *n);

typedef struct N {
    struct N *next;
    u32 f4;
    u32 f8;
    u32 fc;
    u8 pad[0xd2 - 0x10];
    u16 d2;
    u16 d4;
    u16 d6;
    u8 pad2[2];
    u16 da;
} N;

typedef struct {
    u8 pad[0x5a0];
    N *head;
    u8 pad2[0x6ac - 0x5a4];
    u8 mode;
    u8 f0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 pad3[2];
    u8 cnt;
} S;

static inline BOOL bit1(void *n)
{
    return (Unit_GetProperty(UnitActor_GetUnit(n), 8) & 1) != 0;
}

static inline BOOL bit20(void *n)
{
    return (Unit_GetProperty(UnitActor_GetUnit(n), 8) & 0x20) != 0;
}

#define SS(o) ((S *)((o) + 0x2000))

void UnitActorManager_UpdateActorVisualStates(u8 *self)
{
    u8 *r4;
    u32 q;
    S *s;
    N *n;
    s32 r7;
    u32 t;
    s32 nf;
    s32 i;
    s32 rem2;
    s32 v;
    u8 a;
    u8 b;
    u8 c;
    s32 nf2;
    u8 d;

    if (SS(self)->b2) {
        if (SS(self)->cnt != 0) {
            v = SS(self)->cnt - 1;
            if (v < 0) v = 0;
            SS(self)->cnt = v;
        }
    } else if (SS(self)->cnt < 0x1f) {
        v = SS(self)->cnt + 1;
        if (v > 0x1f) v = 0x1f;
        SS(self)->cnt = v;
    }
    nf2 = (SS(self)->b1 == 0);
    t = func_0204925c();
    if (t % 60 < 30) {
        *((u8 *)self + 0x26ad) &= ~8;
        r7 = 0;
    } else {
        *((u8 *)self + 0x26ad) |= 8;
        r7 = 0x1f;
    }
    q = func_0204925c();
    rem2 = q % List_Count(SS(self)->head);
    v = r7 * SS(self)->cnt;
    r7 = v / 31;
    if (r7 < 0) r7 = 0;
    if (r7 > 0x1f) r7 = 0x1f;
    s = SS(self);
    n = s->head;
    nf = 0;
    r4 = self + 0x228;
    goto cond;
body:
    {
        i = 0;
        if (nf2 != 0) {
            switch (s->mode) {
            case 2:
                if (!bit1(n)) {
                    UnitActor_ApplyPaletteTint(n, 0x7c00);
                    goto L4d0;
                }
            case 3:
                if (s->mode != 2) {
                    if (bit1(n)) {
                        UnitActor_ApplyPaletteTint(n, 0x1f);
                        goto L4d0;
                    }
                }
            case 4:
                if (bit20(n)) goto L4d0;
                if (bit1(n)) {
                    UnitActor_ApplyPaletteTint(n, 0x1f);
                } else {
                    UnitActor_ApplyPaletteTint(n, 0x7c00);
                }
                goto L4d0;
            default:
                if (rem2 == nf || (n->da & 0x2080) != 0) {
                    UnitActor_UpdatePaletteEffects(n, r7);
                }
            }
        }
    L4d0:
        if (n->da & 1) {
            q = func_020623ec(n->fc);
            if (UnitActor_SwitchAnimation(self, n, q, (u8)Unit_GetBattleSlotProperty(n->fc, 0x30), 0, 0, 0) != 0) {
                n->da &= ~1;
            }
        }
        if (func_02090ae8() == 0) {
            if (func_02065fcc(n) != 0) {
                if (!(n->da & 4)) {
                    n->da |= 4;
                    UnitActor_GetTilePosition(n, &a, &b);
                    func_020662ac(self + 0x228 + 0x2400, a, b, func_02065d80(UnitActor_GetUnit(n)) != 0, 1);
                    n->d2 = 0;
                    n->d4 = 0;
                    n->d6 = 0;
                    i = 1;
                }
            } else if (n->da & 4) {
                n->da &= ~4;
                UnitActor_GetTilePosition(n, &c, &d);
                func_020662ac(self + 0x228 + 0x2400, c, d, func_02065d80(UnitActor_GetUnit(n)) != 0, 0);
                n->d2 = 0;
                n->d4 = 0;
                n->d6 = 0;
                i = 1;
            }
            if (n->da & 4) {
                func_0206606c(n, 1);
            } else {
                func_0206606c(n, 0);
            }
        }
        if (i != 0 && (n->da & 0x100)) {
            UnitActor_QueueCurrentAnimation(self, n);
        }
    }
    n = n->next;
    nf = (s32)((u32)nf + 1u);
cond:
    if (n != 0) goto body;
    if (SS(self)->mode != 2 && SS(self)->mode != 3 && SS(self)->mode != 4) goto done;
    SS(self)->mode = 0;
done:
    return;
}
