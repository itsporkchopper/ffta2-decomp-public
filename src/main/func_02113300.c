#include "types.h"

extern void func_0201dcb8(void);
extern void func_02089438(s32);
extern void func_ov012_02133764(void);

void func_02113300(u8 *o)
{
    switch (*(s32 *)(o + 8)) {
    case 0:
        *(s32 *)(o + 8) = 3;
        break;
    case 1:
        *(s32 *)(o + 8) = 2;
        func_0201dcb8();
        func_02089438(0);
        break;
    default:
        func_ov012_02133764();
        break;
    }
}
