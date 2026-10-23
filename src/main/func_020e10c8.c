#include "types.h"
extern u8 data_0211e0ec[];
extern u8 data_0211e0f4[];
extern void *data_021316a4;
extern u8 data_021316a8[];
extern void func_02053754(void *);
extern void func_0201dcb8(void *);
extern void func_02009594(void *, u32, u32);
s32 func_020e10c8(void)
{
    if (*(s32 *)(data_0211e0ec + 8) == -1 || data_0211e0ec[1] == 0) return 0;
    func_02053754(data_0211e0f4);
    if (data_021316a4 != 0) {
        func_0201dcb8(data_021316a4);
        data_021316a4 = 0;
    }
    func_02009594(data_021316a8, 0, 6);
    return 1;
}
