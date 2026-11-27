#include "types.h"
typedef struct { u8 pad[0x5b]; u8 b5b; u8 pad2[10]; u16 h66; } E;
typedef struct { u8 pad[0x10]; u8 *p; } R;
typedef struct { u8 pad[7]; u8 b7; } S;
typedef struct { u8 pad[0x78]; void *f78; void *f7c; } O;
extern S *ItemData_GetRecord(s32 a);
extern s32 UnitActor_ResolveAnimationResource(O *o, u32 a, s32 b);
extern R *List_FindByKey(void *p, u32 k);
void UnitActor_SetCachedAnimationLayerItemPaletteOffset(O *o, u32 a, s32 b, s32 i, s32 c)
{
    S *s = ItemData_GetRecord(b);
    R *r;
    u32 k;
    k = a | (UnitActor_ResolveAnimationResource(o, a, c) << 16);
    r = List_FindByKey(o->f7c, k);
    if (r == 0) r = List_FindByKey(o->f78, k);
    if (r == 0) return;
    ((E *)(r->p + i * 0x44))->b5b = s->b7;
    *(u16 *)(r->p + 0x66 + i * 0x44) |= 2;
}
