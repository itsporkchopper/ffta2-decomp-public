#include "types.h"

extern u8 *data_ov007_02142960;
extern void func_02009594(void *p, u32 v, u32 n);
extern void func_02009650(void *src, void *dst, u32 n);

void func_ov007_021354cc(u8 *out)
{
    if (data_ov007_02142960 == 0 || out == 0) {
        return;
    }
    func_02009594(out, 0, 0x218);
    out[0] = data_ov007_02142960[0x83];
    *(s32 *)(out + 4) = ((s32)(*(u32 *)(data_ov007_02142960 + 0xa8) << 27)) >> 31;
    func_02009650(data_ov007_02142960 + 0xac, out + 8, 0x20);
    func_02009650(data_ov007_02142960 + 0xcc, out + 0x28, 0x1f0);
}
