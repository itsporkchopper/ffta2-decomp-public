#include "types.h"
extern u8 *data_ov003_0213f0a0;
extern void func_ov003_0213dd74(void);
void func_ov003_0213ddb0(void)
{
    u8 *s;
    u8 *p;
    s32 e, a, d;
    func_ov003_0213dd74();
    s = data_ov003_0213f0a0;
    p = *(u8 **)(s + 0x1bc);
    e = *(s32 *)(s + 0xf0);
    a = *(s32 *)(p + 8);
    d = a - e;
    if (d < 0x30000) {
        *(s32 *)(s + 0xf0) = a - 0x30000;
        return;
    }
    if (d > 0x64000) {
        *(s32 *)(s + 0xf0) = a - 0x64000;
    }
}
