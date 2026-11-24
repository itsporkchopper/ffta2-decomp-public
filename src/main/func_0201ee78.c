#include "types.h"

typedef struct {
    u8 f0, f1, f2, f3;
} S;
extern S gSoftResetControl;

void func_0201ee78(u32 n)
{
    gSoftResetControl.f1 = gSoftResetControl.f1 & ~(1 << n);
}
