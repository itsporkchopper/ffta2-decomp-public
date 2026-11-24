#include "types.h"
typedef struct { u8 pad[0x12]; u16 h12; } T;
extern T *UnitActor_FindFreeCommand(u32);
extern u32 List_Prepend(u32, T *);
T *UnitActor_PrependCommand(u32 a, u8 *o)
{
    T *t = UnitActor_FindFreeCommand(a);
    t->h12 = 1;
    *(u32 *)(o + 0xc4) = List_Prepend(*(u32 *)(o + 0xc4), t);
    return t;
}
