#include "types.h"
extern u8 *data_02131b7c;
extern const u8 data_0211e49c[];
extern s32 func_020e51f0(u32, const u8 *);
s32 func_020f86fc(void)
{
    if (data_02131b7c == 0) return 0;
    return func_020e51f0(*(u32 *)(data_02131b7c + 0xe0), data_0211e49c);
}
