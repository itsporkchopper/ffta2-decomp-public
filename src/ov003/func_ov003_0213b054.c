#include "types.h"
#pragma opt_loop_invariants off

typedef struct W { u8 pad[0x9c]; u8 f0 : 1; u8 f1 : 1; u8 f2 : 1; u8 f3 : 1; u8 f4 : 1; u8 f5 : 1; } W;
typedef struct P { u8 pad[0xd]; u8 b[20]; } P;
extern u8 *data_ov003_0213f0a0;
extern u8 data_021318e4[];
extern W *func_020e89a0(void);
extern u8 *func_020cb7a8(u32 a);
extern u8 *func_020cb738(u32 a);
extern P *func_020cb6c4(u32 a);
extern void func_ov003_0213add0(s32 a, s32 b, u32 c);
extern s32 func_020e8b6c(void);
extern u32 func_0201eb88(u32 a);
extern void func_020e8948(s32 a, u32 b);
extern u32 func_020e89b4(u32 a);
extern s32 func_020e8a70(u32 a);
extern s32 func_020e88e8(u32 a);
extern void func_020d0c20(u32 a, u32 b);

void func_ov003_0213b054(void)
{
    s32 dummy_;
    u32 r9;
    s32 r5;
    s32 r6;
    s32 r7;
    s32 r8;
    P *p;
    s32 t;
    u8 *f;
    volatile s32 neg;
    u8 * volatile row;
    volatile s32 j;
    volatile s32 sel;
    W * volatile base;
    volatile s32 i;
    base = func_020e89a0();
    i = 0;
    goto icond;
ibody:
    j = 0;
    row = (u8 *)base + i * 5;
    neg = -1;
    goto jcond;
jbody:
    r6 = (s8)row[j + 0x74];
    if (r6 == 0) goto inext;
    switch (func_020cb7a8(i)[0]) {
    case 2:
        if (base->f1 != 0) goto jnext;
        break;
    case 5:
        if (base->f2 != 0) goto jnext;
        break;
    case 9:
        if (base->f3 != 0) goto jnext;
        break;
    case 10:
        if (base->f4 != 0) goto jnext;
        break;
    case 0x11:
        if (base->f5 == 0) break;
        goto jnext;
    }
    sel = neg;
    func_ov003_0213add0(r6, i, func_020cb7a8(i)[0]);
    r5 = 0;
    goto pcond;
pbody:
    r8 = 0;
    goto scond;
sbody:
    r9 = data_021318e4[r8];
    if (r5 == 5) {
        sel = r9;
        goto sdone;
    }
    r7 = func_020cb738(*(data_ov003_0213f0a0 + r9 + 0x888a))[1];
    p = func_020cb6c4(r9);
    switch (r6) {
    case 1: r7 += p->b[0]; break;
    case 2: r7 += p->b[1]; break;
    case 3: r7 += p->b[2]; break;
    case 4: r7 += p->b[3]; break;
    case 5: r7 += p->b[4]; break;
    case 6: r7 += p->b[5]; break;
    case 7: r7 += p->b[6]; break;
    case 8: r7 += p->b[7]; break;
    case 9: r7 += p->b[8]; break;
    case 10: r7 += p->b[9]; break;
    case 11: r7 += p->b[10]; break;
    case 12: r7 += p->b[11]; break;
    case 13: r7 += p->b[12]; break;
    case 14: r7 += p->b[13]; break;
    case 15: r7 += p->b[14]; break;
    case 16: r7 += p->b[15]; break;
    case 17: r7 += p->b[16]; break;
    case 18: r7 += p->b[17]; break;
    case 19: r7 += p->b[18]; break;
    case 20: r7 += p->b[19]; break;
    }
    if (r7 > 99) r7 = 99;
    if (r7 != 0) {
        if (func_0201eb88(0) % 100 <= (u32)r7) {
            sel = r9;
            goto sdone;
        }
    }
    r8++;
scond:
    if (r8 < func_020e8b6c()) goto sbody;
sdone:
    if (sel >= 0) goto pdone;
    r5++;
pcond:
    if (r5 < 6) goto pbody;
pdone:
    if (sel >= 0) func_020e8948(r6, sel & 0xff);
jnext:
    j++;
jcond:
    if (j < 5) goto jbody;
inext:
    i++;
icond:
    if (i < 8) goto ibody;
    j = 0;
    f = (u8 *)base + 0x6c;
    goto c1;
b1:
    t = f[j];
    if (t & 2) f[j] = t | 1;
    j++;
c1:
    if (j < 8) goto b1;
    t = 0;
    if (func_020e8a70(func_020e89b4(0xa)) == 0) {
        if (func_020e88e8(0xa) == 0x20) t = 1;
        if (func_020e88e8(0xb) == 0x20) t = 1;
        if (func_020e88e8(0xc) == 0x20) t = 1;
        if (func_020e88e8(0xe) == 0x20) t = 1;
        if (t != 0) {
            func_020d0c20(0x6df, 1);
            func_020d0c20(0x799, 1);
            func_020d0c20(0x79a, 1);
        }
    }
    if (func_020e8a70(func_020e89b4(0x11)) == 0) {
        if (func_020e88e8(0xd) == 0x20) t = 1;
        if (func_020e88e8(0x11) == 0x20) t = 1;
        if (func_020e88e8(0x12) == 0x20) t = 1;
        if (func_020e88e8(0x13) == 0x20) t = 1;
        if (t != 0) {
            func_020d0c20(0x6df, 1);
            func_020d0c20(0x799, 1);
            func_020d0c20(0x79a, 1);
        }
    }
    j = 0;
    f = (u8 *)base + 0x6c;
    goto c2;
b2:
    t = f[j];
    if (t & 2) f[j] = t & ~1;
    j++;
c2:
    if (j < 8) goto b2;
}
