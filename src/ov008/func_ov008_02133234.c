#include "types.h"

typedef struct {
    u8 pad[0xc];
    void (*cb)(u32 a);
} S;

extern u32 data_ov008_02139b00;
extern u16 data_ov008_02139b04[];
extern void (*data_ov008_02139b10[])(S *s);

extern void func_02094160(u32 a);
extern u32 func_020a48b0(void);
extern void func_02099e50(u32 a, u32 b);
extern u32 func_020a3ef4(void);
extern u32 func_0210a5a8(void);
extern void func_0210a5e4(void);
extern u32 func_020d0bf8(u32 a);
extern void func_ov008_02132fc0(u32 *out, u32 a);
extern void func_ov008_02133034(u32 *p, u32 a);
extern void func_ov008_0213306c(u32 *out, u32 a);
extern u32 func_0201ead8(void);
extern u32 func_020ca450(void);
extern u32 func_020ca3f8(u8 *a, u8 *b);
extern u32 func_0205355c(u32 h);
extern u32 func_02053a58(u32 h);
extern void func_020538e0(u32 h);
extern void func_0205373c(u32 h);
extern void func_0205361c(u32 *h);
extern void func_020a2ae8(u32 a);
extern void func_02088120(u32 a, u32 b);

u32 func_ov008_02133234(S *s)
{
    struct { u8 b0; u8 b1; u32 h; } L;
    u32 r4, r5, r6, r7, r8;
    u32 r;

    L.h = -1;
    r5 = 0;
    r6 = r5;
    r4 = 5;
    func_02094160(0x1a);
    func_02099e50(func_020a48b0(), 1);
    while (func_020a3ef4() == 0) {
        s->cb(1);
    }
    data_ov008_02139b00 = -1;
    if (func_0210a5a8() == 0) {
        if (func_020d0bf8(0x4c) == 1) {
            func_ov008_02132fc0(&data_ov008_02139b00, 0xc351);
            r7 = 0;
            for (;;) {
                r8 = func_0201ead8();
                r = func_020ca450();
                if (r & 4) {
                    r6 = 1;
                }
                if (r6 != 0 && (r & 2)) {
                    if (func_020ca3f8(&L.b1, &L.b0) != 0) {
                        r8 = 1;
                    }
                }
                if (func_0205355c(data_ov008_02139b00) == 3) {
                    if (r8 & 3) {
                        break;
                    }
                    r7++;
                    if (r7 >= 0x78) {
                        break;
                    }
                }
                s->cb(1);
            }
        }
    } else {
        r5 = 2;
        func_0210a5e4();
    }
    func_ov008_0213306c(&L.h, r5);
    for (;;) {
        r5 = func_02053a58(L.h);
        if (func_0205355c(data_ov008_02139b00) == 3) {
            func_020538e0(L.h);
        }
        switch (func_0205355c(L.h)) {
        case 7:
            if (((u32 *)data_ov008_02139b10)[r5] != 0) {
                func_0205373c(data_ov008_02139b00);
                func_0205373c(L.h);
                for (;;) {
                    if (func_0205355c(data_ov008_02139b00) == 6 && func_0205355c(L.h) == 5) {
                        break;
                    }
                    s->cb(1);
                }
                data_ov008_02139b00 = -1;
                func_0205361c(&L.h);
                s->cb(1);
                if (r5 == 2) {
                    return 1;
                }
                data_ov008_02139b10[r5](s);
                func_ov008_02132fc0(&data_ov008_02139b00, data_ov008_02139b04[r5]);
                func_ov008_0213306c(&L.h, r5);
            }
            break;
        case 4:
            break;
        case 5:
            func_0205361c(&L.h);
            goto done;
        case 9:
            if (func_020d0bf8(0x4c) == 1 && func_020d0bf8(0x30) == 0) {
                func_020a2ae8(10);
            } else {
                func_0205373c(L.h);
                func_ov008_02133034(&data_ov008_02139b00, 0xc352);
            }
            break;
        default:
            if (r4 != r5) {
                if (func_0205355c(L.h) == 3) {
                    if (data_ov008_02139b00 == -1) {
                        func_ov008_02132fc0(&data_ov008_02139b00, data_ov008_02139b04[r5]);
                    } else {
                        func_ov008_02133034(&data_ov008_02139b00, data_ov008_02139b04[r5]);
                    }
                    r4 = r5;
                }
            }
            break;
        }
        s->cb(1);
    }
done:
    r6 = 0;
    r7 = 0;
    for (;;) {
        r8 = func_0201ead8();
        r = func_020ca450();
        if (r & 4) {
            r6 = 1;
        }
        if (r6 != 0 && (r & 2)) {
            if (func_020ca3f8(&L.b1, &L.b0) != 0) {
                r8 = 1;
            }
        }
        if (func_0205355c(data_ov008_02139b00) == 3) {
            if ((r8 & 3) != 0 || ++r7 >= 0x78) {
                func_0205373c(data_ov008_02139b00);
                break;
            }
        }
        s->cb(1);
    }
    for (;;) {
        if (func_0205355c(data_ov008_02139b00) == 6) {
            data_ov008_02139b00 = -1;
            break;
        }
        s->cb(1);
    }
    if (func_020d0bf8(0x4c) == 1) {
        func_02088120(2, 1);
    }
    return 0;
}
