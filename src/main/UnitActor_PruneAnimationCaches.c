#include "types.h"
typedef struct Nd { struct Nd *next; u32 f4, f8; u32 fc; u32 f10; } Nd;
typedef struct { u8 pad[0x74]; Nd *f74; Nd *f78; Nd *f7c; u8 pad2[0x5a]; u16 fda; } O;
extern u32 UnitActor_ResolveAnimationResource(O *o, u32 x, BOOL f);
extern Nd *List_FindByKey(Nd *l, u32 k);
extern Nd *List_Remove(Nd *l, Nd *n);
extern Nd *List_Prepend(Nd *l, Nd *n);
extern void func_0205d178(void *a, O *o);
extern void func_0205d0d4(void *a, O *o);

s32 UnitActor_PruneAnimationCaches(void *a, O *o, u32 x)
{
    u32 k;
    Nd *n;
    k = UnitActor_ResolveAnimationResource(o, x, (o->fda & 4) != 0);
    if (o->f74 != 0 && o->f74->fc != (x | (k << 16))) return 0;
    n = List_FindByKey(o->f7c, x);
    if (n != 0) {
        o->f7c = List_Remove(o->f7c, n);
        func_0205d178(a, o);
        o->f7c = List_Prepend(o->f7c, n);
    } else {
        n = List_FindByKey(o->f78, x | (k << 16));
        if (n != 0) {
            o->f78 = List_Remove(o->f78, n);
            func_0205d0d4(a, o);
            o->f78 = List_Prepend(o->f78, n);
        }
    }
    return 1;
}
