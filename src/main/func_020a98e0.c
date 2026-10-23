#include "types.h"
extern s32 func_020a9804(s32);
extern void func_020a9670(void);
s32 func_020a98e0(void)
{
    if (func_020a9804(0) == 0) return 0;
    func_020a9670();
    return 1;
}
