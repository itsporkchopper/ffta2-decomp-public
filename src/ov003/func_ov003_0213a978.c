#include "types.h"

extern u8 *data_ov003_0213f0a0;
extern s32 func_020d0c50(u32 a);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off

void func_ov003_0213a978(void)
{
    s32 t, j, i, k;
    i = 0;
    goto c1;
b1:
    *(data_ov003_0213f0a0 + i + 0x888a) = 0;
    i++;
c1:
    if (i <= 0x20) goto b1;
    i = 0;
    goto c2;
b2:
    j = 0xaa;
    goto c3;
b3:
    t = func_020d0c50((u16)j);
    if (t == i) {
        u8 *c = data_ov003_0213f0a0 + 0x888a;
        (*(u8 (*)[1])(c + i))[0]++;
    }
    j++;
c3:
    if (j <= 0xbd) goto b3;
    i++;
c2:
    if (i <= 0x1f) goto b2;
}
