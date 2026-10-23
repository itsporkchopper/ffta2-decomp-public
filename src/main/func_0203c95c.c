#include "types.h"
typedef struct {
    u8 pad[0x3dd8];
    u32 f3dd8; u32 f3ddc; u32 f3de0; u32 f3de4; u32 f3de8;
} C;
extern struct { u32 a, b, c; } data_02128f94;
extern void func_02009594(void *p, s32 v, s32 n);
void func_0203c95c(C *p, u32 a, u32 b, u32 c)
{
    func_02009594(p, 0, 0x3dec);
    p->f3dd8 = a;
    p->f3ddc = b;
    p->f3de0 = c;
    p->f3de4 = data_02128f94.b;
    p->f3de8 = data_02128f94.c;
}
