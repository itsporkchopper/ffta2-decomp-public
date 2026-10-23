#include "types.h"
typedef struct {
    u8 pad[0x3ddc];
    u32 (*f3ddc)(void);
} C;
extern u8 data_0211c0bc[];
extern u32 func_0201fe38(void *p);
extern u32 func_0201fea0(u32 h);
extern void func_0201ff60(u32 a, u32 b, u32 c);
void func_0203c9ac(C *p, u32 *out)
{
    u32 r;
    out[0] = func_0201fe38(data_0211c0bc);
    r = func_0201fea0(out[0]);
    out[1] = p->f3ddc();
    func_0201ff60(out[0], out[1], r);
}
