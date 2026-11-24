#include "types.h"

extern u32 data_02127764;
extern u8 data_02127838[];
extern void OS_WakeupThreadDirect(u8 *p);

void func_020208d8(void)
{
    if (data_02127764 == 0) {
        return;
    }
    OS_WakeupThreadDirect(data_02127838);
}
