#include "types.h"

typedef struct { u8 pad0[0xa]; u16 ha; u8 b; u8 c; } Src;
typedef struct { void *p0; u16 h4; u16 h6; u16 h8; u16 ha; } Out;

extern Src *ItemData_GetRecord(u32 a);
extern void *Efx_RequestMagicResource(u32 a, u32 b);
extern s32 ItemData_IsTypeFifteenToSeventeenNineteenTwentyOrTwentyFour(u32 a);

s32 BattleVisual_RequestItemEffectResource(u32 a, Out *o)
{
    Src *s = ItemData_GetRecord(a);
    if (s->ha == 0) return 0;
    o->p0 = Efx_RequestMagicResource(s->ha, s->b);
    if (o->p0 == 0) return 0;
    o->h4 = a;
    o->h6 = s->b;
    o->h8 = s->c;
    if (ItemData_IsTypeFifteenToSeventeenNineteenTwentyOrTwentyFour(a) != 0) o->ha = 0x20; else o->ha = 0x1f;
    return 1;
}
