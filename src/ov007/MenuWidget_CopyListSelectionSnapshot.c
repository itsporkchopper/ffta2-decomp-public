#include "types.h"
typedef struct {
    u16 f0, f2, f4;
    struct { u16 a, b, c, d; } e[1];
} Out;
extern void MI_CpuFill8(void *p, u32 v, u32 n);

#pragma opt_strength_reduction off
u32 MenuWidget_CopyListSelectionSnapshot(u8 *a, Out *out)
{
    s32 i;
    u8 *s;

    if (a == 0 || out == 0) return 0;
    MI_CpuFill8(out, 0, 0x1e);
    if (a[0x7c] == 0) {
        s = *(u8 **)(a + 0xa8);
        out->f4 = s[0];
        i = 0;
        goto cond;
    body:
        {
            u8 *en = s + i * 12;
            out->e[i].a = en[0x404];
            out->e[i].b = *(u16 *)(en + 0x408);
            out->e[i].d = en[0x405];
            switch (a[0x84]) {
            case 0:
            case 4:
            case 5:
                out->e[i].c = (*(u8 **)(en + 0x40c))[*(u16 *)(en + 0x40a)];
                break;
            case 1:
            case 2:
            case 3:
                out->e[i].c = (*(u16 **)(en + 0x40c))[*(u16 *)(en + 0x40a)];
                break;
            }
        }
        i++;
    cond:
        if (i < out->f4) goto body;
        out->f2 = s[1];
        out->f0 = (s + s[1] * 12)[0x404];
    } else {
        return 0;
    }
    return 1;
}
#pragma opt_strength_reduction reset
