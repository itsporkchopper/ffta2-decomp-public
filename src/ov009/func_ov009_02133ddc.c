#include "types.h"

typedef struct {
    u8 pad[0x2c];
    u32 w2c;
} G;

extern G *data_ov009_02134e6c;
extern void func_0201e80c(u32 a, u32 b, u32 c);
extern void func_0210dd04(u32 a, u32 b);

void func_ov009_02133ddc(u32 a, u32 b)
{
    func_0201e80c(a, b, 0);
    data_ov009_02134e6c->w2c = 0;
    func_0210dd04(a, 0x90a7);
}
