#include "types.h"

typedef struct { u8 pad[0x144]; u32 f144; } I;
typedef struct N { struct N *next; u8 pad[0xc]; I *p10; } N;
typedef struct {
    u8 pad[0x2000];
    u8 pad2[0x5a4];
    u32 f5a4;
    u8 pad3[0x8];
    N **f5b0;
    N *f5b4[5];
} W;

extern const u16 data_02119c70[];
extern u32 func_020582bc(u32, u32);
extern N *List_FindByKey(N *, u32);
extern N *List_Remove(N *, N *);
extern N *List_Prepend(N *, N *);
extern void func_0203f4bc(u32, I *, I *);
extern void UnitActor_ApplyAnimationDirection(void *, N *, u32, u32);
extern void func_0203ed18(I *, u32, u32);

#pragma opt_lifetimes off
void UnitActorManager_BindProjectionAnimations(W *w, void *o, u32 msg, u32 a3)
{
    s32 i;
    s32 z;
    u32 t;
    N *n;
    const u16 *tab = data_02119c70;
    if (msg != 0x91) return;
    t = a3;
    t <<= 16;
    t >>= 16;
    i = 0;
    z = i;
    goto cond;
body:
    n = List_FindByKey(w->f5b4[i], func_020582bc(t, i) | (tab[i] << 16));
    w->f5b4[i] = List_Remove(w->f5b4[i], n);
    w->f5b4[i] = List_Prepend(w->f5b4[i], n);
    if (w->f5b0[i] != 0) {
        w->f5b0[i]->p10->f144 &= ~1;
        func_0203f4bc(w->f5a4, n->p10, w->f5b0[i]->p10);
    }
    n->p10->f144 |= 1;
    n->p10->f144 &= ~0x80;
    UnitActor_ApplyAnimationDirection(o, n, 0, 0);
    func_0203ed18(n->p10, z, 1);
    w->f5b0[i] = n;
    i++;
cond:
    if (i < 5) goto body;
}
