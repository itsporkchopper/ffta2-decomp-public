#include "types.h"

extern u8 *data_ov005_02138dc0;
extern u8 *func_020e89a0(void);
extern u8 *func_020cb688(s32);
extern void func_ov005_021347f8(void *, s32, s32, s32);

void func_ov005_02134f38(void *buf)
{
    u16 a, b, c;
    s32 i;
    u8 *q;
    q = func_020e89a0();
    a = 0;
    b = 0;
    c = 0;
    i = 0;
    goto c1;
b1:
    {
        s32 v;
        u8 *s;
        u8 *r = q + *(s32 *)(data_ov005_02138dc0 + 0x3e8) * 5;
        v = *(s8 *)(r + 0x74 + i);
        if (v == 0) goto out;
        s = func_020cb688(v);
        a = a + s[5];
        b = b + s[4];
        c = c + s[3];
    }
    i++;
c1:
    if (i < 5) goto b1;
out:
    func_ov005_021347f8(buf, 0x10, 3, a);
    func_ov005_021347f8(buf, 0x16, 3, b);
    func_ov005_021347f8(buf, 0x1c, 3, c);
}
