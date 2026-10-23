#include "types.h"

typedef struct {
    u32 pad[4];
    u32 f10;
    u8 f14;
} G;

extern G *data_02128fac;
extern void func_02009594(u32 a, u32 b, u32 c);

void func_02041770(void)
{
    func_02009594(data_02128fac->f10, 0, data_02128fac->f14 << 2);
}
