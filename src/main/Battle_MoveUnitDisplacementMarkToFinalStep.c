#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_propagation off
typedef struct { u8 pad[0x1a]; u8 n : 4; } H;
void Battle_MoveUnitDisplacementMarkToFinalStep(H *o)
{
    s32 i;
    s32 last;
    s32 f;
    i = f = 0;
    last = o->n - 1;
    goto cond;
body:
    if (*(u16 *)((u8 *)o + 0x64 + i * 0x38) & 0x400) f = 1;
    *(u16 *)((u8 *)o + 0x64 + i * 0x38) &= ~0x400;
    i++;
cond:
    if (i < last) goto body;
    if (f != 0) {
        *(u16 *)((u8 *)o + 0x64 + last * 0x38) |= 0x400;
    }
}
#pragma opt_strength_reduction reset
#pragma opt_propagation reset
