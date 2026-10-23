#include "types.h"

extern u8 data_0211d520[];
extern u8 data_0211d540[];
extern u32 data_02131448[];
extern u32 data_02131450[];
extern void func_020cba08(void);
extern u32 func_020a3f8c(u8 *a, s32 b, s32 c);
extern u32 *func_020a4004(u32 h, u8 *name, u32 idx, u32 d, s32 e, s32 f);
extern void func_0201f188(u32);

#pragma opt_propagation off
void func_020cb968(u32 a, u32 b)
{
    u32 s = a << 17;
    u32 h;
    s32 i;

    func_020cba08();
    h = func_020a3f8c(data_0211d520, 7, 0);
    i = 0;
    goto cond;
body:
    {
        u32 *p = func_020a4004(h, data_0211d540, i + (s >> 16), b, 1, 1);
        data_02131448[i] = p[4];
        data_02131450[i] = (u32)p;
        i++;
    }
cond:
    if (i < 2) goto body;
    if (h == 0) {
        return;
    }
    func_0201f188(h);
}
#pragma opt_propagation reset
