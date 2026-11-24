#include "types.h"

typedef struct { u8 pad[8]; s32 f8; u8 pad2[0x144 - 0xc]; u32 f144; } I;
typedef struct N { struct N *next; u8 pad[8]; u32 fc; I *p10; } N;
typedef struct O {
    u8 pad[0x74];
    N *f74;
    N *f78;
    N *f7c;
    u8 pad2[0xf4 - 0x80];
    u8 bf4;
} O;
typedef struct { u8 pad[0x2000]; u8 pad2[0x5a4]; u32 f5a4; } W;

extern void *UnitActor_GetUnit(O *);
extern u32 func_02062208(void *);
extern u32 UnitActor_ResolveAnimationResource(O *, u32, u32);
extern u32 func_020582e0(W *, u32, u32, u32, u32, u32);
extern N *List_FindByKey(N *, u32);
extern N *List_Remove(N *, N *);
extern N *List_Prepend(N *, N *);
extern BOOL func_02040040(I *);
extern void func_0203f2f8(I *, u32);
extern void SpriteAnim_SetPaused(I *, u32);
extern void func_0203f4bc(u32, I *, I *);
extern void func_0203e0e0(u32, I *);
extern BOOL func_0203eeb8(I *, u32);
extern void UnitActorManager_SetAnimationFrame(W *, O *, u32);
extern void UnitActor_SetPaletteUpdatesEnabled(O *, u32);
extern void UnitActor_PollPaletteReady(W *, O *);
extern void UnitActor_ApplyAnimationDirection(O *, N *, u32, u32);
extern void func_02058248(O *, N *, u32);
extern void UnitActorManager_BindProjectionAnimations(W *, O *, u32, u32);
extern N *func_02057fb0(W *, O *);
extern void UnitActor_RefreshAnimationPaletteOffset(O *);
extern u32 Unit_GetProperty(void *, u32);
extern void UnitActor_UpdateAnimationPaletteOffset(O *, N *);
extern I *func_02058190(W *, u32);
extern I *SpriteAnim_Create(u32, u32, u32, u32, u32);

static inline BOOL bit20(O *o) { return (Unit_GetProperty(UnitActor_GetUnit(o), 8) & 0x20) != 0; }

#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_common_subs off
u32 UnitActor_LoadAnimationCacheEntry(W *w, O *o, u32 a, u32 b, u32 p4, u32 p5, u32 p6, u32 p7, u32 p8, u32 p9)
{
    u32 one;
    u32 r11;
    u32 lc;
    s32 r5;
    N *r6;
    u32 r4;
    I *ip;
    if (p7 != 0) {
        if (func_02062208(UnitActor_GetUnit(o)) == 0) return 1;
    }
    one = 1;
    if (a == 0xff) {
        if (o->f74 != 0) o->f74->p10->f144 &= ~1;
        return 1;
    }
    r11 = UnitActor_ResolveAnimationResource(o, (u16)a, p7);
    if (r11 == 0xffff) {
        o->f74 = 0;
        return 1;
    }
    lc = func_020582e0(w, r11, a, b, p5, p8);
    if (lc == 0 && p4 == 0) return 0;
    r5 = 0;
    goto lcond;
lbody:
    if (r5 == 0) {
        r6 = List_FindByKey(o->f78, a | (r11 << 16));
    } else {
        r6 = List_FindByKey(o->f7c, a | (r11 << 16));
    }
    if (r6 == 0) goto lnext;
    if (o->bf4 & 2) {
        r6->p10->f144 |= 0x40000000;
    } else {
        r6->p10->f144 &= ~0x40000000;
    }
    func_0203f2f8(r6->p10, p8);
    if (p4 == 0 && r6 == o->f74) {
        UnitActorManager_SetAnimationFrame(w, o, 0);
        UnitActor_SetPaletteUpdatesEnabled(o, p9);
        return 1;
    }
    r4 = 0;
    if (func_02040040(r6->p10) && lc != 0) goto l790;
    if (r6 != o->f74) {
        r6->p10->f144 &= ~1;
    }
    goto l8c4;
l790:
    if (r5 == 0) {
        o->f78 = List_Remove(o->f78, r6);
        o->f78 = List_Prepend(o->f78, r6);
    } else {
        o->f7c = List_Remove(o->f7c, r6);
        o->f7c = List_Prepend(o->f7c, r6);
    }
    if (p4 != 0 && r6 != o->f74) {
        r6->p10->f144 &= ~1;
        goto l8c4;
    }
    if (o->f74 != 0 && r6 != o->f74) {
        func_0203f4bc(w->f5a4, r6->p10, o->f74->p10);
    }
    if (p4 == 0 && o->f74 != 0) {
        o->f74->p10->f144 &= ~1;
    }
    r4 = 1;
    if (p4 == 0) {
        r6->p10->f144 |= 1;
        r6->p10->f144 &= ~0x80;
        if (func_0203eeb8(r6->p10, p6) == 0) p6 = 0;
        UnitActor_ApplyAnimationDirection(o, r6, p6, 0);
        o->f74 = r6;
        UnitActor_PollPaletteReady(w, o);
        UnitActor_SetPaletteUpdatesEnabled(o, p9);
        UnitActorManager_SetAnimationFrame(w, o, 0);
    }
l8c4:
    func_02058248(o, r6, (u16)a);
    if (r4 != 0 && p4 == 0) UnitActorManager_BindProjectionAnimations(w, o, r11, a);
    return r4;
lnext:
    r5++;
lcond:
    if (r5 < 2) goto lbody;
    r6 = func_02057fb0(w, o);
    if (r6 == 0) return 0;
    UnitActor_RefreshAnimationPaletteOffset(o);
    if (!bit20(o)) {
        r6->p10 = SpriteAnim_Create(w->f5a4, r11, a, b == 0, p5);
        func_0203f2f8(r6->p10, p8);
        SpriteAnim_SetPaused(r6->p10, 1);
    } else {
        ip = func_02058190(w, a | (r11 << 16));
        r6->p10 = ip;
        if (ip != 0) {
            one = 0;
            ip->f8++;
        } else {
            r6->p10 = SpriteAnim_Create(w->f5a4, r11, a, b == 0, p5);
            func_0203f2f8(r6->p10, p8);
            SpriteAnim_SetPaused(r6->p10, 1);
            r6->p10->f144 |= 0x100000;
        }
    }
    UnitActor_UpdateAnimationPaletteOffset(o, r6);
    if (o->bf4 & 2) {
        r6->p10->f144 |= 0x40000000;
    } else {
        r6->p10->f144 &= ~0x40000000;
    }
    r6->fc = a | (r11 << 16);
    if (p4 != 0) {
        r6->p10->f144 &= ~1;
    } else {
        if (func_02040040(r6->p10)) {
            if (o->f74 != 0) {
                func_0203f4bc(w->f5a4, r6->p10, o->f74->p10);
            }
            if (p4 == 0 && o->f74 != 0) {
                o->f74->p10->f144 &= ~1;
            }
            o->f74 = r6;
            UnitActor_PollPaletteReady(w, o);
            UnitActor_SetPaletteUpdatesEnabled(o, p9);
        }
        r6->p10->f144 |= 1;
        r6->p10->f144 &= ~0x80;
    }
    if (one != 0) func_0203e0e0(w->f5a4, r6->p10);
    if (b != 0) {
        o->f7c = List_Prepend(o->f7c, r6);
    } else {
        o->f78 = List_Prepend(o->f78, r6);
    }
    if (func_0203eeb8(r6->p10, p6) == 0) p6 = 0;
    UnitActor_ApplyAnimationDirection(o, r6, p6, 0);
    func_02058248(o, r6, (u16)a);
    return 0;
}
