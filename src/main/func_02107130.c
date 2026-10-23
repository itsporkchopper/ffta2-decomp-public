#include "types.h"

typedef struct { u32 f0; u32 f4; } H;
extern H data_02132410;

void func_02107130(u32 a)
{
    data_02132410.f4 = a;
}
