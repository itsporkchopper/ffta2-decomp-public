#include "types.h"
typedef struct { u8 pad[0x10]; u8 b10; u8 p; u16 h12; } T;
extern T *UnitActor_EnqueueCommand(u32, u32);
void UnitActor_QueuePaletteOverrideUpdate(u32 a, u32 b)
{
    T *t = UnitActor_EnqueueCommand(a, b);
    t->h12 = 1;
    t->b10 = 0xe;
}
