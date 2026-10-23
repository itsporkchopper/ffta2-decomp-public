#include "types.h"
typedef struct { u32 f0, f4, f8, fc; } G;
extern G data_02131cf0;
void func_02101ba0(u32 a)
{
    data_02131cf0.fc = a;
}
