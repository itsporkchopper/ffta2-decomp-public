#include "types.h"

typedef struct N { struct N *n0; } N;
typedef struct { u8 pad[0x2000]; u8 pad2[0x5a0]; N *f5a0; } W;

extern BOOL UnitActorManager_ShouldPreferRecycledAnimationCacheEntry(W *);
extern N *UnitActorManager_FindFreeAnimationCacheEntry(W *);
extern N *UnitActor_RecycleAnimationCacheEntry(W *, N *);

N *UnitActorManager_AcquireAnimationCacheEntry(W *w, N *a)
{
    N *r = 0;
    N *p;
    if (!UnitActorManager_ShouldPreferRecycledAnimationCacheEntry(w) || a == 0) {
        r = UnitActorManager_FindFreeAnimationCacheEntry(w);
    }
    if (a == 0) return r;
    if (r == 0) {
        r = UnitActor_RecycleAnimationCacheEntry(w, a);
        if (r == 0) {
            p = w->f5a0;
            goto cond;
        body:
            if (p != a) {
                r = UnitActor_RecycleAnimationCacheEntry(w, p);
                if (r != 0) goto out;
            }
            p = p->n0;
        cond:
            if (p != 0) goto body;
        out:
            if (r == 0) r = UnitActorManager_FindFreeAnimationCacheEntry(w);
        }
    }
    return r;
}
