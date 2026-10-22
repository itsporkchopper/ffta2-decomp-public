#include "types.h"

extern u8 *data_ov007_02142960;
extern void func_02009650(void *src, void *dst, u32 n);

u8 func_ov007_0213557c(u32 id, u8 *dst, s32 max)
{
    s32 i = 0;
    u8 *p = data_ov007_02142960;
    if (p != 0 && *(u16 *)(p + 0x80) == id) {
        goto cond;
body:
        if (i >= max) {
            goto done;
        }
        func_02009650(p + 0xcc + i * 0x7c, dst + i * 0x20, 0x20);
        i++;
cond:
        p = data_ov007_02142960;
        if (i < p[0x82]) goto body;
    }
done:
    return i;
}
