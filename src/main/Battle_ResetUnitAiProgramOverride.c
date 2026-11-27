#include "types.h"

typedef struct { u8 pad[0x18]; u16 h18; u8 pad2[0x23]; u8 b3d; u8 b3e; } P;

extern P *Unit_GetProperty(void *, s32);

void Battle_ResetUnitAiProgramOverride(void *a)
{
    P *p = Unit_GetProperty(a, 1);
    p->b3d = 0;
    p->b3e = 0;
    p->h18 = 0xff;
}
