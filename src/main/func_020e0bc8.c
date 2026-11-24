#include "types.h"
extern s32 func_020e0e70(u32, u32);
extern void UiTextPanel_HideById(s32);
void func_020e0bc8(u32 a)
{
    u8 i = 0;
    goto cond;
body:
    UiTextPanel_HideById(func_020e0e70(a, i));
    i++;
cond:
    if (i < 3) goto body;
}
