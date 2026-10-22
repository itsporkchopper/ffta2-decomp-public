#include "types.h"

extern u32 data_02127764;
extern u8 data_02127838[];
extern void func_0200738c(u8 *p);

void func_020208d8(void)
{
    if (data_02127764 == 0) {
        return;
    }
    func_0200738c(data_02127838);
}
