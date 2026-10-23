#include "types.h"
extern struct { u32 f0; u32 f4; } data_021301f4;
extern void func_0208610c(u32);
extern void func_0201ffe8(u32);
void func_020a9250(void)
{
    if (data_021301f4.f4 != 0) {
        func_0208610c(data_021301f4.f4);
        data_021301f4.f4 = 0;
    }
    if (data_021301f4.f0 == 0) return;
    func_0201ffe8(data_021301f4.f0);
    data_021301f4.f0 = 0;
}
