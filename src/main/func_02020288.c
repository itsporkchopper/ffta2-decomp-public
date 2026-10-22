#pragma opt_common_subs off
#pragma opt_lifetimes off
#pragma opt_propagation off
#include "types.h"

typedef struct {
    u32 a, b;
} P8;
typedef struct {
    u16 a;
    u16 b;
    u8 pad4[4];
    s8 kind;
    u8 pad9;
    s16 cnt;
} Hdr;
typedef struct {
    u8 pad[0x24];
    s32 f24;
    u32 pad28;
    s32 f2c;
} Rd;

extern s8 data_021277e7;
extern u8 *data_02127790;
extern s8 data_021277e6;
extern s32 data_021277bc;
extern Hdr *data_021277d0;
extern Rd data_021277f0;
extern s32 data_021277c0[];
extern s32 data_0212778c;
extern s32 data_02127788;
extern s32 data_021277e0;
extern s32 data_021277dc;
extern P8 data_02127780;
extern P8 data_02127770;
extern P8 data_02127778;
extern P8 data_02127768;
extern s32 data_021277b8;
extern s32 data_02127794;
extern s32 data_0212779c;
extern s32 data_021277d8;
extern s32 data_02127798;

extern void func_02009594(void *p, s32 v, s32 n);
extern s32 func_0200c57c(void *p, u32 a, u32 b);
extern void func_020201c0(void);
extern void func_020201e8(void);
extern void func_020093e0(void *dst, void *src, u32 n);
extern void func_020094b4(void *dst, void *src, u32 n);

void func_02020288(s32 a)
{
    u16 *r4;
    u16 *r5;
    s32 k;
    s32 i;
    u16 *r8;
    u16 *r9;
    s32 j;
    s32 t;
    s32 n;
    s32 m;
    s32 u;

    if (data_021277e7 == 0) {
        return;
    }
    if (a == 0) {
        r4 = (u16 *)(data_02127790 + 0x480);
        r5 = (u16 *)(data_02127790 + 0x1480);
    } else {
        r4 = (u16 *)(data_02127790 + 0xc80);
        r5 = (u16 *)(data_02127790 + 0x1c80);
    }
    if (data_021277e6 != 0) {
        func_02009594(r4, 0, 0x800);
        func_02009594(r5, 0, 0x800);
        if (data_021277e6 > 1) {
            data_021277e6--;
        }
        return;
    }
    r8 = (u16 *)(data_02127790 + 0x2480);
    n = data_021277bc;
    r9 = (u16 *)(data_02127790 + 0x2c80);
    if (n <= 0) {
        func_0200c57c(&data_021277f0, (data_021277d0->cnt - 1) * 8 + 0x24, 0);
        m = data_021277c0[1] - 0x10;
        u = m - 0x14;
        data_021277bc = u - ((data_021277d0->cnt - 1) << 3);
        func_020201c0();
        data_0212778c = 0;
        data_02127788 = 0;
        return;
    }
    i = 0;
    switch (data_021277d0->kind) {
    case 0:
        break;
    case 1:
        if (data_021277e0 == 0) {
            k = data_021277dc;
            m = data_0212778c;
            if (m <= k && k < m + 0x400) {
                data_02127770.a = data_02127780.a;
                data_02127770.b = data_02127780.b;
                data_02127768.a = data_02127778.a;
                data_02127768.b = data_02127778.b;
                data_021277b8 = n;
                data_021277e0 = data_021277f0.f2c - data_021277f0.f24;
                data_02127788 = m;
            }
        }
        if (data_02127794 > 0) {
            k = data_02127794 * 2;
            func_020093e0(r9 + data_0212779c, r5, k);
            func_020093e0(r8 + data_0212779c, r4, k);
            i += data_02127794;
        }
        break;
    case 2:
        break;
    }
    func_020201e8();
    data_0212778c += 0x400;
    switch (data_021277d0->kind) {
    case 0:
        func_020094b4(r8, r4, 0x800);
        func_020094b4(r9, r5, 0x800);
        return;
    case 1:
        break;
    default:
        return;
    }
    if (data_021277d8 <= data_0212778c) {
        t = data_021277d8 & 0x3ff;
        data_0212778c = data_02127788;
        j = 0;
        do {
            r4[i] = r8[j];
            r5[i] = r9[j];
            j++;
            i++;
        } while (j != t && i != 0x400);
        data_02127780.a = data_02127770.a;
        data_02127780.b = data_02127770.b;
        data_02127778.a = data_02127768.a;
        data_02127778.b = data_02127768.b;
        data_021277bc = data_021277b8;
        func_0200c57c(&data_021277f0, data_021277e0, 0);
        k = data_021277dc & 0x3ff;
        if (j == t) {
            goto cond;
        body:
            func_020201e8();
            data_0212778c += 0x400;
            j = k;
            do {
                r4[i] = r8[j];
                r5[i] = r9[j];
                i++;
                j++;
            } while (i != 0x400 && j != 0x400);
            k = 0;
        cond:
            if (i < 0x400) goto body;
            data_02127794 = 0x400 - j;
        } else {
            data_02127794 = t - j;
            data_02127798 = k;
        }
        data_0212779c = j & 0x3ff;
        return;
    }
        j = data_02127798;
        if (j < i) {
            k = 0x400 - i;
        } else {
            k = 0x400 - j;
        }
        t = k * 2;
        func_020093e0(r9 + j, r5 + i, t);
        func_020093e0(r8 + j, r4 + i, t);
        i += k;
        u = j + k;
        k = u & 0x3ff;
        data_0212779c = k;
        data_02127794 = 0x400 - u;
        data_02127798 = 0;
        if (i >= 0x400) {
            return;
        }
        func_020201e8();
        k = 0x400 - i;
        j = k * 2;
        t = data_0212778c + 0x400;
        data_0212778c = t;
        func_020093e0(r9, r5 + i, j);
        func_020093e0(r8, r4 + i, j);
        data_0212779c = k & 0x3ff;
        data_02127794 = 0x400 - k;
        return;
}
