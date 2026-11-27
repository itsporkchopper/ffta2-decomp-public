#include "types.h"
#pragma opt_propagation off
#pragma opt_common_subs off
#pragma opt_loop_invariants off

typedef struct { u8 pad[0x144]; u32 f144; } I;
typedef struct N { struct N *next; u8 pad[0x8]; u32 fc; I *p10; } N;
typedef struct {
    u8 pad[0x2000];
    u8 pad2[0x5a0];
    N *f5a0;
    u32 f5a4;
    N *f5a8;
    u32 pad3[2];
    N *f5b4[5];
} W;

extern const u16 gUnitActorProjectionSpriteResourceIds[];
extern u32 UnitActorManager_ResolveProjectionAnimationId(u32, u32);
extern N *List_FindByKey(N *, u32);
extern N *UnitActorManager_AcquireAnimationCacheEntry(W *, N *);
extern I *SpriteAnim_Create(u32, u32, u32, u32, u32);
extern void SpriteAnim_SetSecondaryLayerPaletteLoadingEnabled(I *, u32);
extern void SpriteAnim_SetPaused(I *, u32);
extern void SpriteAnim_AddToActiveList(u32, I *);
extern N *List_Prepend(N *, N *);
extern BOOL SpriteAnim_AreResourcesReady(I *);

BOOL UnitActorManager_LoadProjectionAnimationCacheEntries(W *w, u32 msg, u32 a2, u32 a3, u32 a4, u32 a5)
{
    N *buf[5];
    N *t;
    BOOL ok;
    u32 r6;
    N *n;
    const u16 *tab = gUnitActorProjectionSpriteResourceIds;
    N *p;
    s32 i;
    if (msg != 0x91) return 1;
    ok = 1;
    i = 0;
    goto cond;
body:
    r6 = UnitActorManager_ResolveProjectionAnimationId((u16)a2, i);
    buf[i] = List_FindByKey(w->f5b4[i], r6 | (tab[i] << 16));
    if (buf[i] == 0) {
        ok = 0;
        t = buf[i] = UnitActorManager_AcquireAnimationCacheEntry(w, 0);
        if (t == 0) {
            p = w->f5a0;
            goto c2;
        b2:
            if (w->f5a8 != p) {
                t = buf[i] = UnitActorManager_AcquireAnimationCacheEntry(w, p);
                if (t != 0) goto d2;
            }
            p = p->next;
        c2:
            if (p != 0) goto b2;
        d2:
            if (t == 0) goto next;
        }
        n = buf[i];
        n->p10 = SpriteAnim_Create(w->f5a4, tab[i], r6, a3 == 0, a4);
        SpriteAnim_SetSecondaryLayerPaletteLoadingEnabled(n->p10, a5);
        SpriteAnim_SetPaused(n->p10, 1);
        n->fc = r6 | (tab[i] << 16);
        SpriteAnim_AddToActiveList(w->f5a4, n->p10);
        n->p10->f144 &= ~1;
        w->f5b4[i] = List_Prepend(w->f5b4[i], n);
    } else {
        if (SpriteAnim_AreResourcesReady(buf[i]->p10) == 0) ok = 0;
    }
next:
    i++;
cond:
    if (i < 5) goto body;
    return ok;
}
