#include "types.h"
extern u8 *data_ov003_0213f0a0;
void func_ov003_0213dd74(void){ u8 *s; s32 *pd; s32 *pa; s32 a; s32 d; s = data_ov003_0213f0a0; pa = (s32 *)(*(u8 **)(s + 0x1bc) + 4); pd = (s32 *)(s + 0xec); d = *pd; a = *pa; d = a - d;
    if (d < 0x40000) {
        *pd = a - 0x40000;
        return;
    }
    if (d > 0xc0000) {
        *pd = a - 0xc0000;
    }
}
