#include "types.h"
extern u8 *Battle_GetContext(void);
extern void func_02061190(u32 *, u32, u32, u32);
s32 func_02068a48(u8 *self)
{
    u32 v;
    *(u32 *)(self + 0x208) = *(u32 *)(Battle_GetContext() + 0xc380);
    if (*(u32 *)(self + 0x208) == 0) {
        func_02061190(&v, 0, 1, 0);
        *(u32 *)(self + 0x208) = v;
    }
    return 2;
}
