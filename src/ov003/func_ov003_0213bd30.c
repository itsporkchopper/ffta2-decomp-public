#include "types.h"
extern u8 *data_ov003_0213f0a0;
void func_ov003_0213bd30(s32 *p) {
    s32 a = *(s32 *)(data_ov003_0213f0a0 + 0x118);
    s32 b = *(s32 *)(data_ov003_0213f0a0 + 0x11c);
    s32 x = p[1] + a;
    s32 y = p[2] + b;
    if (x > 0xf8000) p[1] = 0xf8000 - a;
    if (x < 0x8000) p[1] = 0x8000 - *(s32 *)(data_ov003_0213f0a0 + 0x118);
    if (y < 0x8000) p[2] = 0x8000 - *(s32 *)(data_ov003_0213f0a0 + 0x11c);
    if (y > 0xb8000) p[2] = 0xb8000 - *(s32 *)(data_ov003_0213f0a0 + 0x11c);
}
