#include "types.h"
typedef struct Nd { struct Nd *next; u32 f4, f8, fc, f10; } Nd;
extern u32 UnitActorManager_ResolveProjectionAnimationId(u32 a, s32 b);
extern Nd *List_FindByKey(Nd *l, u32 k);
extern Nd *List_Remove(Nd *l, Nd *n);
extern void SpriteAnim_Release(u32 a, u32 b);
extern void MI_CpuFill8(void *a, s32 b, s32 c);
extern const u16 gUnitActorProjectionSpriteResourceIds[];

#pragma opt_strength_reduction off
#pragma opt_common_subs off
void UnitActorManager_ReleaseProjectionAnimationCacheEntries(u8 *a, u32 x)
{
    s32 i;
    const u16 *w;
    if (*(u32 *)(a + 0x25a8) == 0) return;
    i = 0;
    w = gUnitActorProjectionSpriteResourceIds;
    goto cond;
body:
    if (*(Nd **)(a + i * 4 + 0x25b4) != 0) {
        Nd *n = List_FindByKey(*(Nd **)(a + i * 4 + 0x25b4), UnitActorManager_ResolveProjectionAnimationId(x, i) | (w[i] << 16));
        u32 *tab = *(u32 **)(a + 0x25b0);
        if ((Nd *)tab[i] == n) tab[i] = 0;
        if (n != 0) {
            *(Nd **)(a + i * 4 + 0x25b4) = List_Remove(*(Nd **)(a + i * 4 + 0x25b4), n);
            SpriteAnim_Release(*(u32 *)(a + 0x25a4), n->f10);
            MI_CpuFill8(n, 0, 0x14);
        }
    }
    i++;
cond:
    if (i < 5) goto body;
}
#pragma opt_strength_reduction reset
#pragma opt_common_subs reset
