#include "types.h"

extern u32 data_02127764;
extern u8 data_02127838[];
extern void func_0201e408(u8 *p);

void func_02020900(void)
{
    if (data_02127764 == 0) {
        return;
    }
    func_0201e408(data_02127838);
}
