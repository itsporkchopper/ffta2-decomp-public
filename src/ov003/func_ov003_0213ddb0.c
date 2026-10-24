#include "types.h"
extern u8 *data_ov003_0213f0a0;
extern void func_ov003_0213dd74(void);
void func_ov003_0213ddb0(void){ u8 *s; s32 *pd; s32 *pa; s32 a; s32 d; func_ov003_0213dd74(); s = data_ov003_0213f0a0; pa = (s32 *)(*(u8 **)(s + 0x1bc) + 8); pd = (s32 *)(s + 0xf0); d = *pd; a = *pa; d = a - d;
    if (d < 0x30000) {
        *pd = a - 0x30000;
        return;
    }
    if (d > 0x64000) {
        *pd = a - 0x64000;
    }
}
