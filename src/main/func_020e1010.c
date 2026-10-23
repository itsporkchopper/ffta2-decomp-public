#include "types.h"
extern u8 data_0211e0ec[];
extern u32 data_021316a4;
extern u8 data_021316a8[];
extern void func_02009594(void *, u32, u32);
void func_020e1010(void)
{
    *(s32 *)(data_0211e0ec + 8) = -1;
    data_021316a4 = 0;
    func_02009594(data_021316a8, 0, 6);
    data_0211e0ec[1] = 1;
    data_0211e0ec[0] = 1;
}
