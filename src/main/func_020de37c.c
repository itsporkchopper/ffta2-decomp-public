#include "types.h"

extern s32 func_020e5db4(void *p);
extern void UiSequence_RequestAdvance(void *p);

void func_020de37c(void *p)
{
    s32 r;
    if (p == 0) return;
    r = func_020e5db4(p);
    if (r != 3 && r != 4) return;
    UiSequence_RequestAdvance(p);
}
