#include "types.h"

extern u32 data_021276f4;
extern u8 data_02127634[];
extern void func_0200738c(u8 *p);

void func_0201f670(void)
{
    if (data_021276f4 == 0) {
        return;
    }
    func_0200738c(data_02127634);
}
