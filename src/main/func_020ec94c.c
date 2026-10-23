#include "types.h"
typedef struct { u32 f0, f4, f8; } G;
extern G data_02131b50;
extern u32 func_0201db30(u32, void *, u32, u32);
extern void func_020ec878(void);
void func_020ec94c(void)
{
    data_02131b50.f4 = 0;
    data_02131b50.f8 = func_0201db30(5, func_020ec878, 0x2000, 0xa9);
}
