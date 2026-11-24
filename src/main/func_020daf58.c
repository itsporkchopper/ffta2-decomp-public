#include "types.h"

typedef struct { s32 f0; s32 f4; s32 f8; } A;
extern void UiObj_Create(s32, s32, void *, A *);
extern void func_020dadd0(void);

void func_020daf58(s32 a, s32 b)
{
    A s;
    s.f4 = a;
    s.f8 = b;
    UiObj_Create(0, 0x230, func_020dadd0, &s);
}
