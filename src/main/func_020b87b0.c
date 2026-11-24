#include "types.h"

extern s32 Unit_GetProperty(s32 o, s32 n);
extern void MI_CpuCopy8(s32 src, void *dst, s32 n);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern u32 Unit_CheckEquipment(s32 a, void *buf, u32 mask, s8 idx);

u32 func_020b87b0(s32 a, s32 b)
{
    u32 mask = 0;
    s32 i;
    u16 buf[5];
    u16 buf2[5];
    u16 cur;
    u32 r;
    u32 bit;

    if (a == 0) {
        return 0;
    }
    cur = Unit_GetProperty(a, 0x29);
    if (b == cur) {
        return mask;
    }
    *(u16 *)(a + 0x50) = b;
    MI_CpuCopy8(Unit_GetProperty(a, 0x25), buf, 10);
    r = Unit_CheckEquipment(a, buf, mask, -1);
    if (r & 1) {
        mask |= 0x80000000;
        i = 0;
        goto cond;
body:
        if (buf[i] >= 1 && buf[i] <= 0x19b) {
            bit = 1 << i;
            r = Unit_CheckEquipment(a, buf, bit, i);
            if (r & 1) {
                if (r & 2) {
                    buf[i] = 0;
                    i = 0;
                    mask |= bit;
                } else if (r & 4) {
                    MI_CpuFill8(buf2, 0, 10);
                    buf2[i] = buf[i];
                    r = Unit_CheckEquipment(a, buf2, bit, i);
                    if (r & 2) {
                        buf[i] = 0;
                        i = 0;
                        mask |= bit;
                    }
                }
            }
        }
        i++;
cond:
        if (i < 5) goto body;
    }
    *(u16 *)(a + 0x50) = cur;
    return mask;
}
