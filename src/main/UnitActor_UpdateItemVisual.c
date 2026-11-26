#include "types.h"
typedef struct { u8 pad[7]; u8 b7; u16 h8; } S;
typedef struct { u8 pad[0x9f]; u8 b9f; } T;
typedef struct { u8 pad[0x10]; T *p; } R;
typedef struct { u8 pad[0x74]; R *r; } O;
extern S *ItemData_GetRecord(s32 a);
extern void UnitActor_SetAnimationLayerVisible(O *o, s32 a, s32 b, s32 c);
void UnitActor_UpdateItemVisual(O *o, s32 a, s32 b, s32 c)
{
    S *s1 = ItemData_GetRecord(b);
    S *s2 = ItemData_GetRecord(c);
    if (s1->h8 == s2->h8) {
        o->r->p->b9f = s2->b7;
        return;
    }
    UnitActor_SetAnimationLayerVisible(o, a, 1, 0);
    UnitActor_SetAnimationLayerVisible(o, a, 2, 1);
}
