#include "types.h"

extern struct { u8 pad[0x28]; s32 f28; } data_02132634;
extern void func_021125e4();
extern void *func_0201db30(s32, void *, s32, s32);

void func_02112884(void)
{
    data_02132634.f28 = 1;
    func_0201db30(3, func_021125e4, 0x1000, 0xbc);
}
