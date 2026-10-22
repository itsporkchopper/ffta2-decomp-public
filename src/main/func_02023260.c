#include "types.h"

typedef struct { u8 b[0x1c]; } Slot;

extern struct { Slot slots[8]; u32 e0; u8 e4; } data_02127f28;
extern void func_02009594(void *, u32, u32);
extern void func_020276b8(u32);

#pragma opt_strength_reduction off
void func_02023260(void)
{
    s32 i;

    i = 0;
    goto c;
b:
    func_02009594(&data_02127f28.slots[i], 0, 0x1c);
    i++;
c:
    if (i < 8) goto b;
    data_02127f28.e0 = 0;
    data_02127f28.e4 = 0;
    func_020276b8(3);
}
