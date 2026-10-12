#include "types.h"

typedef struct {
    s16 x;
    s16 pad;
    s32 p4;
    s32 p8;
    void (*cb)(s32);
} C;

typedef struct {
    u8 pad[0x7c];
    void *f7c;
} Obj;

typedef struct {
    u16 a;
    u16 b;
} Pr;

typedef struct {
    u8 pad[8];
    u8 *g;
} Glob;

extern Glob data_ov004_0213e0c8;
extern void func_020e8964(C *, s32);
extern void func_0201eb08(void);
extern Obj *func_020b1cfc(s32, s32, void *, s32);
extern void func_020b48f4(void *, s32);
extern void func_ov004_0213bf1c(C *);
extern void func_ov004_0213b74c(void);
extern void func_ov004_0213b380(void);
extern void func_020e0efc(s32, s32, s32);
extern void func_020e0ac0(s32, s32, s32, s32);
extern void func_020b274c(Obj *, s32);
extern void func_020a2ae8(s32);
extern void func_020e0bfc(s32, s32);
extern s32 func_0201ead8(void);
extern void func_020ca4ac(void);
extern s32 func_020e0cc0(s32);
extern void func_020e0b90(s32);
extern void func_020b26d8(Obj *);
extern s32 func_020b204c(Obj *);
extern u8 *func_02083330(void);

void func_ov004_0213c4cc(C *a)
{
    s32 k;
    s32 i;
    s32 z;
    Obj *r11;
    Obj *r4;
    s32 flag2;
    s32 flag;
    Pr *src;
    u32 n;
    Pr *dst;

    func_020e8964(a, 0x20);
    func_0201eb08();
    i = 0;
    z = i;
    goto c1;
b1:
    *(u8 *)(data_ov004_0213e0c8.g + i + 0xd64) = z;
    *(u8 *)(data_ov004_0213e0c8.g + i + 0xd6e) = z;
    *(u8 *)(data_ov004_0213e0c8.g + i + 0xd78) = z;
    i++;
c1:
    if (i < 10) goto b1;
    *(u8 *)(data_ov004_0213e0c8.g + 0xd62) = 0;
    *(u8 *)(data_ov004_0213e0c8.g + 0xd61) = 0;
    *(u8 *)(data_ov004_0213e0c8.g + 0xd60) = 0;
    k = 1;
    *(s32 *)(data_ov004_0213e0c8.g + 0x8ef0) = k;
    r11 = func_020b1cfc(0, 0x1c4, func_ov004_0213b74c, 0);
    func_020b48f4(r11->f7c, 0);
w1:
    if (*(s8 *)(data_ov004_0213e0c8.g + 0xd60) == 0) {
        a->cb(k);
        goto w1;
    }
    func_ov004_0213bf1c(a);
    r4 = func_020b1cfc(0, 0x1c4, func_ov004_0213b380, 0);
    flag = flag2 = *(s8 *)(data_ov004_0213e0c8.g + 0x8d9d);
    if (flag != 0) {
        func_020e0efc(0, 0, -0xac);
        func_020e0ac0(0, 0x80, 0x3e98, 0);
    }
    func_020e0efc(2, 0, 0xad);
    func_020e0ac0(1, 0x81, 0x23de, 0);
    func_020b48f4(r4->f7c, 0);
    func_020b274c(r4, 0);
    if (flag2 == 0) {
        func_020b48f4(r11->f7c, 1);
    }
loop:
    if (*(s8 *)(data_ov004_0213e0c8.g + 0xd61) != 0) {
        func_020a2ae8(4);
        goto done;
    }
    if (flag != 0) {
        func_020a2ae8(0xc);
        func_020b274c(r4, 1);
        func_020e0bfc(0x80, 0);
        func_020b48f4(r4->f7c, 1);
        *(s32 *)(data_ov004_0213e0c8.g + 0x8ef0) = 0;
        func_0201eb08();
        for (;;) {
            k = func_0201ead8();
            if (*(s8 *)(data_ov004_0213e0c8.g + 0xd63) != 0) {
                k = 2;
                func_020ca4ac();
                a->cb(1);
            }
            if (k & 2) {
                func_020a2ae8(4);
                break;
            }
            a->cb(1);
        }
        func_0201eb08();
        *(s32 *)(data_ov004_0213e0c8.g + 0x8ef0) = 1;
        func_020b48f4(r11->f7c, 1);
        func_020b48f4(r4->f7c, 0);
        func_020b274c(r4, 0);
        func_020e0bfc(0x80, 1);
        flag = 0;
    }
    k = func_0201ead8();
    if (flag2 != 0) {
        if (func_020e0cc0(0x80) == 3) {
            k = 0x400;
            func_020ca4ac();
            a->cb(1);
        }
    }
    if (flag2 != 0 && (k & 0x400)) {
        func_020a2ae8(0xc);
        func_020b274c(r4, 1);
        func_020e0bfc(0x80, 0);
        func_020b48f4(r11->f7c, 0);
        func_020b48f4(r4->f7c, 1);
        *(s32 *)(data_ov004_0213e0c8.g + 0x8ef0) = 0;
        func_0201eb08();
        for (;;) {
            k = func_0201ead8();
            if (*(s8 *)(data_ov004_0213e0c8.g + 0xd63) != 0) {
                k = 2;
                func_020ca4ac();
                a->cb(1);
            }
            if (k & 2) {
                func_020a2ae8(4);
                break;
            }
            a->cb(1);
        }
        func_0201eb08();
        *(s32 *)(data_ov004_0213e0c8.g + 0x8ef0) = 1;
        func_020b48f4(r11->f7c, 1);
        func_020b48f4(r4->f7c, 0);
        func_020b274c(r4, 0);
        func_020e0bfc(0x80, 1);
    }
    a->cb(1);
    goto loop;
done:
    func_020e8964(a, 1);
    func_020e0b90(0x80);
    func_020e0b90(0x81);
    func_020b26d8(r11);
    func_020b26d8(r4);
    k = 1;
w2:
    if (func_020b204c(r11) == 0) {
        a->cb(k);
        goto w2;
    }
    k = 1;
w3:
    if (func_020b204c(r4) == 0) {
        a->cb(k);
        goto w3;
    }
    src = (Pr *)(data_ov004_0213e0c8.g + 0x9f4);
    dst = (Pr *)(func_02083330() + 0x29ec);
    n = 5;
    do {
        u16 t0 = src->a;
        u16 t1 = src->b;
        src++;
        dst->a = t0;
        dst->b = t1;
        dst++;
    } while (--n != 0);
}
