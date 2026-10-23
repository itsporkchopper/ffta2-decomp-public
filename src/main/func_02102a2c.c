#include "types.h"
typedef struct { u32 f0, f4, f8, fc; u8 f10; } G;
extern G data_02131cf0;
void func_02102a2c(void)
{
    data_02131cf0.f10++;
}
