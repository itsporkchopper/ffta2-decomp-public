#include "types.h"

typedef struct N { struct N *n0; struct N *n4; u32 p8; u32 pc; u32 p10; } N;
typedef struct { u8 pad[0x74]; N *f74; N *f78; N *f7c; } O;
typedef struct { u8 pad[0x2000]; u8 pad2[0x5a4]; u32 f5a4; } W;

extern BOOL SpriteAnim_AreResourcesReady(u32);
extern N *List_Remove(N *, N *);
extern void SpriteAnim_Release(u32, u32);

N *UnitActor_RecycleAnimationCacheEntry(W *w, O *o)
{
    N *p = o->f7c;
    N *r = 0;
    N *n;
    if (p != 0) {
        if (p->n0 == 0 && o->f74 == p) {
        } else {
            r = p;
            goto cf7c;
        bf7c:
            r = n;
        cf7c:
            n = r->n0;
            if (n != 0) goto bf7c;
            goto tf7c;
        lf7c:
            if (r != o->f74 && SpriteAnim_AreResourcesReady(r->p10)) {
                o->f7c = List_Remove(o->f7c, r);
                goto df7c;
            }
            r = r->n4;
        tf7c:
            if (r != 0) goto lf7c;
        df7c:;
        }
    }
    if (r == 0) {
        p = o->f78;
        if (p == 0) return 0;
        if (p->n0 != 0) {
            r = p;
            goto cf78;
        bf78:
            r = n;
        cf78:
            n = r->n0;
            if (n != 0) goto bf78;
            goto tf78;
        lf78:
            if (r != o->f74 && SpriteAnim_AreResourcesReady(r->p10)) {
                o->f78 = List_Remove(o->f78, r);
                goto df78;
            }
            r = r->n4;
        tf78:
            if (r != 0) goto lf78;
        df78:;
        }
    }
    if (r == 0) return 0;
    SpriteAnim_Release(w->f5a4, r->p10);
    r->p10 = 0;
    r->pc = 0;
    return r;
}
