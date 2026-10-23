#include "types.h"

extern struct { u8 pad[0x2bc]; s32 f2bc; } data_0212eb3c;
extern void func_02009594(void *p, u32 v, u32 n);

void func_0208668c(void)
{
    func_02009594(&data_0212eb3c, 0, 0x2d8);
    data_0212eb3c.f2bc = -1;
}
