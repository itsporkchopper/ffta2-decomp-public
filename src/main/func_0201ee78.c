#include "types.h"

typedef struct {
    u8 f0, f1, f2, f3;
} S;
extern S data_02126020;

void func_0201ee78(u32 n)
{
    data_02126020.f1 = data_02126020.f1 & ~(1 << n);
}
