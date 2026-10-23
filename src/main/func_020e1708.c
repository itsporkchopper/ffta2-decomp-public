#include "types.h"

typedef struct {
    u8 p0;
    u8 f1;
    u8 p2[2];
    s32 h;
    s32 w;
} G;

typedef struct {
    u16 f0;
    u16 f2;
    union {
        u16 w;
        struct {
            u8 b0 : 1;
            u8 b1 : 1;
            u8 r : 6;
            u8 hi;
        } b;
    } f4;
} P;

extern G data_0211e0ec;
extern P data_021316a8;
extern void func_020e168c(void);
extern void func_0205384c(void);
extern void func_02084e74(u16 id, void *buf);
extern void func_020a19d0(s32 h, s32 n);
extern void func_02053788(s32 w, void *buf);
extern void *func_02086094(s32 a, s32 b);
extern void func_02009594(void *p, s32 v, s32 n);
extern void func_020e11dc(void *p, u16 id);
extern s32 func_0204ab94(void *p);
extern void func_02084f5c(void *a, s32 b, s32 c, void *d);
extern void func_0208610c(void *p);
extern void func_0201db30(s32 a, void *f, s32 b, s32 c);

void func_020e1708(P *p)
{
    u8 buf[16];
    void *r5;
    if (data_0211e0ec.w == -1) {
        return;
    }
    if (p->f4.b.b0 == 0 && p->f4.b.b1 == 0) {
        return;
    }
    if (data_0211e0ec.f1 == 0) {
        return;
    }
    data_0211e0ec.f1 = 0;
    if (data_021316a8.f4.b.b0 == 1 && p->f4.b.b0 == 1) {
        func_0205384c();
        func_02084e74(p->f0, buf);
        func_020a19d0(data_0211e0ec.h, 0x3200);
        func_02053788(data_0211e0ec.w, buf);
        data_0211e0ec.f1 = 1;
    } else if (data_021316a8.f4.b.b1 == 1 && p->f4.b.b1 == 1) {
        func_0205384c();
        r5 = func_02086094(5, 0xc8);
        func_02009594(r5, 0, 0xc8);
        func_020e11dc(r5, p->f0);
        func_02084f5c(r5, func_0204ab94(r5), 0, buf);
        func_020a19d0(data_0211e0ec.h, 0x3200);
        func_02053788(data_0211e0ec.w, buf);
        func_0208610c(r5);
        data_0211e0ec.f1 = 1;
    } else {
        func_0201db30(5, func_020e168c, 0x1000, 0xaf);
        data_0211e0ec.f1 = 0;
    }
    data_021316a8.f0 = p->f0;
    data_021316a8.f2 = p->f2;
    data_021316a8.f4.w = p->f4.w;
}
