#include "types.h"
typedef struct { u32 f0, f4, f8, fc; u8 f10; } G;
extern G data_02131cf0;
u8 func_02102a1c(void)
{
    return data_02131cf0.f10;
}
