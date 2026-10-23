#include "types.h"
typedef struct { s32 id; s16 f4; s16 f6; u16 f8; s16 fa; s16 fc; u8 pad[2]; u8 sub[0x1c]; u8 f2c; u8 b2d : 1; u8 pad3[2]; } Ent;
typedef struct { Ent e[9]; s32 f1b0; s32 f1b4; s32 f1b8; s32 f1bc; s32 f1c0; s32 f1c4; u8 pad[0x6c0 - 0x1c8]; u8 f6c0; u8 pad2[0x14]; u8 f6d5; u8 f6d6; u8 pad3[0x1d]; s32 f6f4; u8 pad4[0x76c - 0x6f8]; u8 f76c; u8 pad5[0x864 - 0x76d]; u32 f864; } G5;
extern struct { u8 pad[0xc]; s32 fc; u8 pad2[4]; s32 f14; u8 pad3[0x3c]; s32 f54; } data_02130174;
extern G5 data_02130510;
extern s32 data_02130c04[];
extern s16 data_0211d2bc[];
extern void func_02009594(void *, s32, s32);
extern s32 func_020acea4(s32);
extern void func_020a2ae8(s32);
extern void func_02061300(void *, s32, s32);
extern void func_020ada80(void);
extern s32 func_020a5e30(s32, void *, s32);
extern void func_020a5e60(s32);
extern void func_020a5dec(void *);
extern s32 func_020b4e18(s32, s32);
extern s32 func_02002c84(s32, s32);
extern void func_020a6c08(void *, s32);
extern float _fflt(s32);
extern float _fmul(float, float);
extern s32 _ffix(float);
#pragma opt_strength_reduction off
#pragma opt_common_subs off
s32 func_020ac718(s32 mode) {
    s32 b[9];
    s32 a[4];
    u8 k;
    s32 x;
    u8 n;
    u8 y;
    u8 i;
    Ent *e;
    func_02009594(b, 0, 0x24);
    func_02009594(a, 0, 0x10);
    if (data_02130174.fc == 0 || data_02130174.f14 == 0 || data_02130174.f14 == 6) {
        return 0;
    }
    if (data_02130510.f1b0 != 1) {
        return 0;
    }
    if (((data_02130510.f864 << 27) >> 31) == 0) {
        return 0;
    }
    data_02130510.f1b4 = mode;
    switch (mode) {
    case 0:
        break;
    case 2:
    case 4:
        if (data_02130510.f6d6 != 0) {
            n = data_02130510.f76c;
            if (n <= 6 && data_02130510.f6c0 == n) {
                func_020acea4(data_02130510.f6f4);
                if (data_02130510.f76c == 1) {
                    func_020a2ae8(8);
                }
                return 1;
            }
            k = 0;
            goto c1;
        b1:
            x = data_02130510.f6c0 - 4 + k;
            if (n > 6) goto wa;
            if (x < 0 || x >= n) goto n1;
            goto st1;
        wa:
            goto wb;
        wc:
            x += n;
        wb:
            if (x < 0) goto wc;
            goto we;
        wd:
            x -= n;
        we:
            if (x >= n) goto wd;
        st1:
            b[k] = data_02130c04[x];
        n1:
            k++;
        c1:
            if (k < 9) goto b1;
            data_02130510.f6c0 = data_02130510.f6c0 + 1;
            if (data_02130510.f6c0 == data_02130510.f76c + 1) {
                data_02130510.f6c0 = 1;
            }
        } else {
            k = 1;
            goto c2;
        b2:
            x = k - 1;
            a[x] = data_02130510.e[k].id;
            k++;
        c2:
            if (k <= 4) goto b2;
            func_02061300(b, data_02130510.f6c0 - 4, 9);
            k = 0;
            goto c3;
        b3:
            b[k] = a[k];
            k++;
        c3:
            if (k < 4) goto b3;
            data_02130510.f6c0 = data_02130510.f6c0 + 1;
            if (data_02130510.f6c0 > 0x14) {
                data_02130510.f6c0 = 0x14;
                return 0;
            }
        }
        break;
    case 1:
    case 3:
        if (data_02130510.f6d6 != 0) {
            n = data_02130510.f76c;
            if (n <= 6 && data_02130510.f6c0 == 1) {
                func_020acea4(data_02130c04[n - 1]);
                if (data_02130510.f76c == 1) {
                    func_020a2ae8(8);
                }
                return 1;
            }
            k = 0;
            goto c4;
        b4:
            x = data_02130510.f6c0 - 6 + k;
            if (n > 6) goto xa;
            if (x < 0 || x >= n) goto n4;
            goto st4;
        xa:
            goto xb;
        xc:
            x += n;
        xb:
            if (x < 0) goto xc;
            goto xe;
        xd:
            x -= n;
        xe:
            if (x >= n) goto xd;
        st4:
            b[k] = data_02130c04[x];
        n4:
            k++;
        c4:
            if (k < 9) goto b4;
            data_02130510.f6c0 = data_02130510.f6c0 - 1;
            if ((data_02130510.f6c0 & 0xff) == 0) {
                data_02130510.f6c0 = data_02130510.f76c;
            }
        } else {
            k = 0;
            a[0] = 0;
            goto c5;
        b5:
            a[k + 1] = data_02130510.e[k].id;
            k++;
        c5:
            if (k < 4) goto b5;
            func_02061300(b, data_02130510.f6c0 - 6, 9);
            k = 0;
            goto c6;
        b6:
            if (a[k] != 0) {
                b[k] = a[k];
            }
            k++;
        c6:
            if (k < 4) goto b6;
            data_02130510.f6c0 = data_02130510.f6c0 - 1;
            if ((data_02130510.f6c0 & 0xff) == 0) {
                data_02130510.f6c0 = 1;
                return 0;
            }
        }
        break;
    }
    func_020ada80();
    data_02130174.f54 = b[4];
    switch (mode) {
    case 0:
        break;
    case 2:
    case 4:
        if (func_020a5e30(data_02130510.e[0].id, b, 9) == 0) {
            func_020a5e60(data_02130510.e[0].id);
        }
        func_020a5dec(b);
        i = 0;
        goto c7;
    b7:
        e = &data_02130510.e[i];
        e->id = b[i];
        e->b2d = (func_020b4e18(e->id, 8) & 1) != 0;
        e->f4 = data_0211d2bc[i + 1];
        e->fa = data_0211d2bc[i];
        if ((u8)(i - 3) <= 1) {
            e->fc = func_02002c84((e->fa - e->f4) << 1, 10);
        } else {
            e->fc = func_02002c84(e->fa - e->f4, 10);
        }
        func_020a6c08(e->sub, e->id);
        i++;
    c7:
        if (i < 9) goto b7;
        data_02130510.f1b0 = 2;
        data_02130510.f1b8 = 0x1000;
        data_02130510.f1bc = 0x500;
        data_02130510.f1c0 = 0x2000;
        data_02130510.f1c4 = 0x200;
        if (mode == 4) {
            i = 0;
            goto c8;
        b8:
            data_02130510.e[i].fc = _ffix(_fmul(_fflt(data_02130510.e[i].fc), 2.0f));
            i++;
        c8:
            if (i < 9) goto b8;
            data_02130510.f1bc = _ffix(_fmul(_fflt(data_02130510.f1bc), 2.0f));
            data_02130510.f1c4 = _ffix(_fmul(_fflt(data_02130510.f1c4), 2.0f));
            data_02130510.f6d5 = 10;
        }
        break;
    case 1:
    case 3:
        if (func_020a5e30(data_02130510.e[8].id, b, 9) == 0) {
            func_020a5e60(data_02130510.e[8].id);
        }
        func_020a5dec(b);
        i = 0;
        goto c9;
    b9:
        e = &data_02130510.e[i];
        e->id = b[i];
        e->b2d = (func_020b4e18(e->id, 8) & 1) != 0;
        if (i != 0) {
            e->f4 = data_0211d2bc[i - 1];
        }
        e->fa = data_0211d2bc[i];
        if ((u8)(i - 4) <= 1) {
            e->fc = func_02002c84((e->fa - e->f4) << 1, 10);
        } else {
            e->fc = func_02002c84(e->fa - e->f4, 10);
        }
        func_020a6c08(e->sub, e->id);
        i++;
    c9:
        if (i < 9) goto b9;
        data_02130510.f1b0 = 2;
        data_02130510.f1b8 = 0x1000;
        data_02130510.f1bc = 0x500;
        data_02130510.f1c0 = 0x2000;
        data_02130510.f1c4 = 0x200;
        if (mode == 3) {
            i = 0;
            goto c10;
        b10:
            data_02130510.e[i].fc = _ffix(_fmul(_fflt(data_02130510.e[i].fc), 2.0f));
            i++;
        c10:
            if (i < 9) goto b10;
            data_02130510.f1bc = _ffix(_fmul(_fflt(data_02130510.f1bc), 2.0f));
            data_02130510.f1c4 = _ffix(_fmul(_fflt(data_02130510.f1c4), 2.0f));
            data_02130510.f6d5 = 10;
        }
        break;
    }
    data_02130510.f864 |= 6;
    data_02130510.f864 &= ~1;
    data_02130510.f864 |= 9;
    return 1;
}
