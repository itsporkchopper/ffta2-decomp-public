#include "types.h"

typedef struct { u8 pad[0x150]; u8 *f150; } I;
typedef struct N { struct N *next; u8 pad[0xc]; I *p10; } N;
typedef struct O { u8 pad[0x74]; N *f74; u8 pad2[0x62]; u16 fda; } O;
typedef struct {
    u8 pad[0x2000];
    u8 pad2[0x5ac];
    u8 *f5ac;
    N **f5b0;
    N *f5b4[5];
} W;

extern u32 UnitActor_LoadAnimationCacheEntry(W *, O *, u32, u32, u32, u32, u32, u32, u32, u32);
extern void UnitActorManager_SetAnimationPaused(W *, O *, u32);
extern N *func_02058ba4(O *);
extern u8 *List_FindByKey(u8 *, u8 *);
extern u8 *List_Remove(u8 *, u8 *);
extern u8 *List_Append(u8 *, u8 *);
extern void *UnitActor_GetUnit(O *);
extern u32 func_02065d94(void *);
extern void SpriteAnim_DetachInstance(I *, u8 *);
extern void SpriteAnim_AttachInstance(I *, u8 *);

#pragma opt_common_subs off
#pragma opt_strength_reduction off
u32 UnitActor_LoadAnimationBindings(W *w, O *o, u32 a, u32 b, u32 p4, u32 p5, u8 p6, u32 p7, u32 p8)
{
    u32 r;
    N *q;
    s32 i;
    N *p;
    u32 off;
    if (o->fda & 0x100) {
        r = UnitActor_LoadAnimationCacheEntry(w, o, a, b, p4, p5, p6, (o->fda & 4) != 0, p7, p8);
    } else {
        r = UnitActor_LoadAnimationCacheEntry(w, o, a, b, p4, p5, p6, (o->fda & 4) != 0, p7, p8);
        if (p5 != 0) {
            UnitActor_LoadAnimationCacheEntry(w, o, a, b, 1, p5, p6, (o->fda & 4) == 0, p7, p8);
        }
    }
    if (p4 != 0) return r;
    if (r != 0) UnitActorManager_SetAnimationPaused(w, o, 0);
    if (o->f74 != 0) {
        if (o->f74->p10->f150 == 0) {
            q = func_02058ba4(o);
            if (q != 0) {
                q->p10->f150 = List_Remove(q->p10->f150, (u8 *)o + 0x1c);
            }
            o->f74->p10->f150 = (u8 *)o + 0x1c;
        } else if (List_FindByKey(o->f74->p10->f150, (u8 *)o + 0x1c) == 0) {
            q = func_02058ba4(o);
            if (q != 0) {
                q->p10->f150 = List_Remove(q->p10->f150, (u8 *)o + 0x1c);
            }
            o->f74->p10->f150 = List_Append(o->f74->p10->f150, (u8 *)o + 0x1c);
        }
    }
    if (func_02065d94(UnitActor_GetUnit(o)) != 0) {
        i = 0;
        goto cond;
    body:
        if (w->f5b0[i] != 0) {
            off = i * 0x54;
            if (List_FindByKey(w->f5b0[i]->p10->f150, w->f5ac + off) == 0) {
                p = w->f5b4[i];
                goto icond;
            ibody:
                if (List_FindByKey(w->f5b4[i]->p10->f150, w->f5ac + off) != 0) {
                    SpriteAnim_DetachInstance(w->f5b4[i]->p10, w->f5ac + off);
                }
                p = p->next;
            icond:
                if (p != 0) goto ibody;
                SpriteAnim_AttachInstance(w->f5b0[i]->p10, w->f5ac + off);
            }
        }
        i++;
    cond:
        if (i < 5) goto body;
    }
    return r;
}
