#include "types.h"
typedef struct Nd { struct Nd *next; u32 f4, f8; u32 fc; u32 f10; } Nd;
typedef struct { u8 pad[0x74]; Nd *f74; Nd *f78; Nd *f7c; } O;
extern Nd *List_Remove(Nd *l, Nd *n);
extern void UnitActorManager_ReleaseProjectionAnimationCacheEntries(void *a, u32 b);
extern void SpriteAnim_Release(u32 a, u32 b);
extern void MI_CpuFill8(void *a, s32 b, s32 c);

s32 UnitActor_TryReleaseAnimationCacheForNonzeroMode(u8 *a, O *o)
{
    Nd *n = o->f7c;
    Nd *r;
    goto c1;
b1:
    if (n == (Nd *)o->f74) return 0;
    n = n->next;
c1:
    if (n != 0) goto b1;
    goto c2;
b2:
    r = o->f7c;
    o->f7c = List_Remove(r, r);
    if (*(O **)(a + 0x2000 + 0x5a8) == o) UnitActorManager_ReleaseProjectionAnimationCacheEntries(a, (u16)r->fc);
    SpriteAnim_Release(*(u32 *)(a + 0x2000 + 0x5a4), r->f10);
    MI_CpuFill8(r, 0, 0x14);
c2:
    if (((volatile O *)o)->f7c != 0) goto b2;
    return 1;
}
