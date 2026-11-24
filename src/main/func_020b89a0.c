#include "types.h"
#pragma opt_lifetimes off

typedef struct {
    u8 b0, b1, b2, b3;
    u16 h4, h6, h8, ha, hc, he;
    u8 pad[12];
} S;

extern s32 Unit_GetProperty(s32 o, s32 n);
extern void MI_CpuCopy8(s32 src, void *dst, s32 n);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void func_020f160c(s32 a);
extern void func_020b9360(s32 a, S *s);
extern void func_020b8644(s32 a, s32 b);
extern s32 func_020bc1e8(s32 a);
extern s32 func_020bae78(s32 a, s32 b);
extern s32 func_020ef574(s32 a, void *buf, u32 mask, s8 idx);
extern void Unit_SetEquipmentSlot(s32 a, u8 i, u32 v, s32 one);

void func_020b89a0(s32 a, u8 b)
{
    S s;
    u16 buf[5];
    u16 buf2[5];
    u16 x28, x29;
    u8 c;
    u16 w;
    s32 i;

    if (a == 0) {
        return;
    }
    MI_CpuFill8(&s, 0, 0x1c);
    x28 = Unit_GetProperty(a, 0x28);
    x29 = Unit_GetProperty(a, 0x29);
    c = Unit_GetProperty(a, 0xb);
    MI_CpuCopy8(Unit_GetProperty(a, 0x25), buf, 10);
    func_020f160c(a);
    s.b0 = Unit_GetProperty(a, 4);
    s.b2 = 0;
    s.b3 = 0;
    s.h4 = 0;
    s.h6 = 0;
    s.b1 = b;
    w = *(u16 *)(a + 0xc);
    s.h8 = Unit_GetProperty(a, 9);
    s.ha = 0;
    s.hc = 0;
    s.he = Unit_GetProperty(a, 8) | 0x8000;
    func_020b9360(a, &s);
    func_020b8644(a, 0);
    if ((w & 0x8000) == 0) {
        *(u16 *)(a + 0xc) &= ~0x8000;
    }
    if (c != (u8)Unit_GetProperty(a, 0xa)) {
        if (func_020bc1e8(a) != 0) {
            if (c != 0x56) {
                *(u8 *)(a + 0xf) = c;
            }
        } else {
            *(u8 *)(a + 0xf) = c;
        }
    }
    if (x28 != 0) {
        if (func_020bae78(a, x28) != 0) {
            *(u16 *)(a + 0x4e) = x28;
        }
    }
    if (x29 != 0) {
        if (func_020bae78(a, x29) != 0) {
            *(u16 *)(a + 0x50) = x29;
        }
    }
    if (func_020ef574(a, buf, 0, -1) != 0) {
        MI_CpuFill8(buf2, 0, 10);
        i = 0;
        goto c1;
b1:
        if (buf[i] >= 1 && buf[i] <= 0x19b) {
            buf2[i] = buf[i];
            if (func_020ef574(a, buf2, 0, i) != 0) {
                buf2[i] = 0;
            }
        }
        i++;
c1:
        if (i < 5) goto b1;
        MI_CpuCopy8((s32)buf2, buf, 10);
    }
    i = 0;
    goto c2;
b2:
    if (buf[i] >= 1 && buf[i] <= 0x19b) {
        Unit_SetEquipmentSlot(a, i, buf[i], 1);
    }
    i++;
c2:
    if (i < 5) goto b2;
}
