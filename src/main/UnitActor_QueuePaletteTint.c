#include "types.h"
typedef struct { u8 pad[0x10]; u8 b10; u8 p; u16 h12; s32 f14; s32 f18; u16 h1c; } T;
extern T *UnitActor_EnqueueCommand(u32, u32);
extern s32 _s32_div_f(s32, s32);
void UnitActor_QueuePaletteTint(u32 a, u32 b, s32 c, s32 d, u16 e)
{
    T *t = UnitActor_EnqueueCommand(a, b);
    t->h12 = 1;
    t->b10 = 0xf;
    t->f14 = d << 12;
    t->h1c = e;
    if (c < 0) {
        t->f18 = 0;
        return;
    }
    t->f18 = _s32_div_f(t->f14, c);
    if (t->f18 <= 0) t->f18 = 1;
}
