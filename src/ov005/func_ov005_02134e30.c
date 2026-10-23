#include "types.h"
#pragma opt_loop_invariants off

extern u8 *data_ov005_02138dc0;
extern u8 *func_020e89a0(void);
extern u8 *func_020cb688(s32);
extern void func_ov005_02134c70(s32, s32, u8 *, s32);

void func_ov005_02134e30(void)
{
    u8 *q, *q0;
    s32 i;
    s32 n = 0;
    s32 base = *(s32 *)(data_ov005_02138dc0 + 0x3e8);
    q0 = func_020e89a0();
    i = 0;
    goto c1;
b1:
    q = q0 + base * 5;
    if (*(s8 *)(q + 0x74 + i) != 0) {
        u8 *s = func_020cb688(*(s8 *)(q + 0x74 + i));
        func_ov005_02134c70(s[0xa], n, s, 0);
        func_ov005_02134c70(s[0xb], n, s, 1);
        func_ov005_02134c70(s[0xc], n, s, 2);
        func_ov005_02134c70(s[0xd], n, s, 3);
        func_ov005_02134c70(s[0xe], n, s, 4);
        func_ov005_02134c70(s[0xf], n, s, 5);
        func_ov005_02134c70(s[0x10], n, s, 6);
        func_ov005_02134c70(s[0x11], n, s, 7);
        n++;
    }
    i++;
c1:
    if (i < 5) goto b1;
}
