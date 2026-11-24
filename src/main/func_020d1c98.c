#include "types.h"
typedef struct { u8 pad[0xfe]; u8 f:1; u8 skip:1; } O;
extern void func_0205e984(u32, u32);
extern void UnitActor_SetAlpha(u32, u32);
void func_020d1c98(O *o, u32 a, u32 b, u32 c)
{
    if (o->skip == 1) return;
    func_0205e984(a, b);
    UnitActor_SetAlpha(a, c);
}
