#include "types.h"
extern u8 *Battle_GetContext(void);
extern void func_020ecd60(u8 *);
void func_0206dc98(s32 n)
{
    s32 i = 0;
    goto cond;
body:
    func_020ecd60(Battle_GetContext() + 0xc5e0);
    i++;
cond:
    if (i < n) goto body;
}
