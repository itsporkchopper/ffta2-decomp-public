#include "types.h"
extern u8 *Battle_GetContext(void);
extern s32 func_020624c8(u8 *a);
extern void func_0205d21c(u8 *a, u8 *b, s32 c);

void func_0206e60c(void)
{
    u8 *p = *(u8 **)(Battle_GetContext() + 0xc000 + 0x358);
    goto cond;
body:
    {
        s32 v = func_020624c8(p);
        func_0205d21c(Battle_GetContext() + 0x1b8 + 0x9c00, p, v);
        p = *(u8 **)p;
    }
cond:
    if (p != 0) goto body;
}
