#include "types.h"
typedef struct { u32 f0, f4, f8; } G;
extern G data_02131b50;
BOOL func_020ec85c(void)
{
    return data_02131b50.f0 == 0;
}
