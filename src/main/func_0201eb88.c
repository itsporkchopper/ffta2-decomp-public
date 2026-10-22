#include "types.h"

typedef struct {
    u64 s, m, a;
} R;
extern R data_02126004;

u32 func_0201eb88(void)
{
    data_02126004.s = data_02126004.m * data_02126004.s + data_02126004.a;
    return data_02126004.s >> 32;
}
