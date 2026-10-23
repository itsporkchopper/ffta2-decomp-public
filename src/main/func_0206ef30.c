#include "types.h"
extern u8 *func_020672ec(void);
extern s32 func_020ef350(u8 *a);

s32 func_0206ef30(void)
{
    if (*(u8 **)(func_020672ec() + 0xc000 + 0x924) == 0) return 1;
    return func_020ef350(*(u8 **)(func_020672ec() + 0xc000 + 0x924));
}
