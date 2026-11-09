#include "types.h"

typedef struct {
    u32 a;
    u32 b;
} E8;

typedef struct {
    u16 h[3];
    u16 f6;
    u16 f8;
    u8 pad_a[6];
    u8 f10;
    u8 f11;
    s8 f12;
    u8 f13;
    u8 f14;
    u8 f15;
    u8 pad_16[0x48 - 0x16];
    s16 f48;
    u8 pad_4a[2];
    u8 f4c;
    u8 flag0 : 1;
    u8 flag1 : 1;
} S;

typedef struct {
    u8 *p;
    u8 pad[0xc];
    u8 f10;
} G;

extern S (data_ov008_02139b60);
extern G (data_ov008_02139b40);
extern u32 (data_ov008_02139bb0[10]);
extern s16 (data_ov008_02139c6c[]);
extern u8 (data_ov008_02139b6a[]);
extern u8 (data_ov008_02139b6d[]);


extern void func_02102a44(s32 a, s32 b);
extern void func_02102a88(s32 a, void *p, s32 b, s32 c, u32 d, u32 e, s32 f, u32 g);
extern void func_02102c24(void *p, u8 a, s8 b, s32 c, s16 d, u32 e, u32 f, s8 g);
extern void func_02102d24(void);
extern u32 func_020cb60c(u32 v);
extern void func_02009594(void *p, u32 v, u32 n);
extern u32 func_ov008_02133634(u32 a, u8 b);

#define TAB ((E8 *)data_ov008_02139bb0[3])
#define C data_ov008_02139c6c
#define B data_ov008_02139b60
#define G40 data_ov008_02139b40

#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
void func_ov008_02138168(void)
{
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    s32 idx;
    s32 v;
    u8 buf[8];

    func_02102a44(0, -1);
    i = 0;
    goto c1;
b1:
    k = 0;
    func_02102a88(-1, &TAB[data_ov008_02139b6a[i] + 0x20], C[4], (s16)(C[6] * i + C[5]), 3, 0, -1, 0);
    if (i == B.f12) {
        k = 3;
    }
    idx = i + 7 + k;
    func_02102c24(&TAB[idx], 0, 0, 0x80, 0x60, 3, 0, -1);
    if (B.flag1 == 1 && B.h[i] != 0) {
        v = 3;
    } else {
        v = 4;
    }
    func_02102c24(&TAB[idx], 1, -1, 0x80, 0x60, 3, 0, v);
    j = 0;
    goto c2;
b2:
    m = 0;
    v = (data_ov008_02139b6d[i] & (1 << j)) ? 3 : 4;
    if (B.f8 != 0) {
        if (B.f14 & (1 << j)) {
            m = -3;
        }
    }
    func_02102c24(&TAB[i + 0xf], j, j, 0x80, m + 0x60, 1, 0, v);
    j++;
c2:
    if (j < 5) goto b2;
    i++;
c1:
    if (i < B.f11) goto b1;
    if (B.flag1 == 1) {
        i = 0x12;
        switch (B.f11) {
        case 2:
            if (B.f8 != 0) {
                i = 0x13;
            } else if (B.h[0] != 0) {
                i = 0x1a;
            } else if (B.h[1] != 0) {
                i = 0x1b;
            } else if (B.h[2] != 0) {
                i = 0x1c;
            }
            break;
        case 3:
            if (B.f8 == 0) {
                if (B.h[0] != 0) {
                    if (B.h[1] != 0) {
                        i = 0x14;
                    } else if (B.h[2] != 0) {
                        i = 0x16;
                    } else {
                        i = 0x1a;
                    }
                } else if (B.h[1] != 0) {
                    if (B.h[2] != 0) {
                        i = 0x15;
                    } else {
                        i = 0x1b;
                    }
                } else {
                    i = 0x1c;
                }
            }
        }
        j = 0;
        goto c3;
b3:
        if (B.f14 & (1 << j)) {
            func_02102a88(-1, &TAB[i], (s16)((u8)(C[15] * (4 - j)) + 0x80), 0x60, 2, 0, -1, 0);
        }
        j++;
c3:
        if (j < 5) goto b3;
    }
    if (B.f10 == 1) {
        i = func_020cb60c(B.f6);
        func_02009594(buf, 1, 5);
        j = 0;
        goto c4;
b4:
        switch (*(u32 *)(G40.p + G40.p[0x1715] * 0x30 + j * 4 + 0x33c)) {
        case 0:
            break;
        case 1:
            k = func_ov008_02133634(i, j) - 1;
            if (buf[k] != 1) {
                if (buf[k] != 0) break;
            }
            buf[k] = 2;
            break;
        case 2:
            k = func_ov008_02133634(i, j);
            if (B.f13 == k) {
                m = k - 1;
                buf[m] = 4;
            } else {
                m = k - 1;
                buf[m] = 3;
            }
            break;
        case 3:
            k = func_ov008_02133634(i, j) - 1;
            if (buf[k] == 1) {
                buf[k] = 0;
            }
            break;
        }
        j++;
c4:
        if (j < 10) goto b4;
        m = 0;
        goto c5;
b5:
        j = 0;
        switch (buf[m]) {
        default:
            i = 4;
            break;
        case 1:
            i = 5;
            break;
        case 2:
            i = 2;
            break;
        case 3:
            i = 1;
            break;
        case 4:
            G40.f10++;
            if (G40.f10 >= 4) {
                G40.f10 = 0;
            }
            if (G40.f10 / 2 > 0) {
                i = 3;
            } else {
                i = 1;
            }
            j = -3;
            func_02102c24(&TAB[14], m, m, 0x80, 0x5d, 1, 0, -1);
            break;
        }
        func_02102a88(-1, &TAB[i], (s16)(C[13] - m * C[15]), (s16)(j + (C[14] + B.f48)), 1, 0, -1, 0);
        m++;
c5:
        if (m < 5) goto b5;
        ((volatile u8 *)((u32 *)TAB)[13])[0x5d] = B.f4c;
        func_02102a88(-1, &TAB[6], 0x80, (s16)(B.f48 + 0x60), 3, 0, -1, 0);
        func_02102a88(-1, &TAB[14], 0x80, (s16)(B.f48 + 0x60), 2, 0, -1, 0);
    }
    if (B.f8 != 0) {
        func_02102a88(-1, &TAB[B.f15 / 12 + 0x29], 0x80, 0x60, 3, 0, -1, 0);
    }
    func_02102d24();
}
#pragma opt_strength_reduction reset
