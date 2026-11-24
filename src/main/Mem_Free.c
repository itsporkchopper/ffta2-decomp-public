#include "types.h"

extern u32 func_0201a9b4(void);
extern void func_0201af2c(u32 a, u32 b);

void Mem_Free(u32 ptr)
{
    if (ptr == 0) {
        return;
    }
    func_0201af2c(func_0201a9b4(), ptr);
}
