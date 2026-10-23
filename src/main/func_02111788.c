#include "types.h"

extern u32 data_021326d4;
extern void func_02112360();
extern void func_02009594(void *p, u32 v, u32 n);

void func_02111788(void)
{
    if (data_021326d4 != 0) {
        func_02112360();
    }
    func_02009594(&data_021326d4, 0, 0x14);
}
