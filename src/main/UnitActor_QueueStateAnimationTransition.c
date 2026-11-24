#include "types.h"
typedef struct { u8 pad[0x10]; u8 b10; u8 b11; u16 h12; u16 h14; } T;
typedef struct { u8 pad[0xda]; u16 f; } O;
extern u32 UnitActor_GetUnit(O *);
extern u32 func_020623ec(u32);
extern u32 UnitActor_GetAnimationIdOrNone(O *);
extern u32 UnitActor_IsAnimationPaused(O *);
extern void UnitActor_SetAnimationFrame(O *, u32);
extern T *UnitActor_EnqueueCommand(u32, O *);
extern u8 UnitActor_GetDirection(O *);
extern void func_02063f04(O *);
extern u32 Unit_GetBattleSlotProperty(u32, u32);
void UnitActor_QueueStateAnimationTransition(u32 a, O *o, u32 c, u32 d)
{
    u32 m;
    T *t;
    if (c != 0) {
        u32 r7 = func_020623ec(UnitActor_GetUnit(o));
        if (d == 0 && r7 != UnitActor_GetAnimationIdOrNone(o)) goto other;
        if (UnitActor_IsAnimationPaused(o) != 0) {
            UnitActor_SetAnimationFrame(o, 0);
            return;
        }
        t = UnitActor_EnqueueCommand(a, o);
        t->h14 = UnitActor_GetAnimationIdOrNone(o);
        t->h12 = 3;
        t->b10 = 4;
        t->b11 = UnitActor_GetDirection(o);
        return;
    }
other:
    m = (c != 0 ? 2 : 0) | 5 | 0x800;
    m = (u16)m;
    func_02063f04(o);
    {
        u32 f = o->f;
        if (f & 0x800) m = (u16)(m | 0x200);
        if (f & 0x1000) m = (u16)(m | 0x400);
        if (f & 0x400) m = (u16)(m | 2);
    }
    t = UnitActor_EnqueueCommand(a, o);
    t->h14 = func_020623ec(UnitActor_GetUnit(o));
    t->h12 = m;
    t->b10 = 0x10;
    t->b11 = UnitActor_GetDirection(o);
    t = UnitActor_EnqueueCommand(a, o);
    if (d != 0) {
        t->h14 = UnitActor_GetAnimationIdOrNone(o);
    } else {
        t->h14 = func_020623ec(UnitActor_GetUnit(o));
    }
    t->h12 = 1;
    t->b10 = 2;
    t->b11 = Unit_GetBattleSlotProperty(UnitActor_GetUnit(o), 0x30);
}
