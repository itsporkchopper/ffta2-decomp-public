#include "types.h"

typedef struct { u32 f0; u32 f4; u32 f8; } H;
extern H data_02132400;
extern void func_020b26d8(u32);

void func_0210647c(void)
{
    if (data_02132400.f0 == 0) return;
    func_020b26d8(data_02132400.f0);
}
