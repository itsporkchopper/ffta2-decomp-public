#include "types.h"

typedef struct {
    u32 f0;
    u32 f4[2];
    u8 pad[1];
    u8 fd;
} G;

extern G *data_02128fac;
extern void func_02009594(u32 a, u32 b, u32 c);

void func_02041744(s32 i)
{
    func_02009594(data_02128fac->f4[i], 0xc0, data_02128fac->fd << 3);
}
