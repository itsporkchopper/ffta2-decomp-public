#include "types.h"
typedef struct {
    u16 f0;
    u8 p2[0xa];
    struct { s32 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1, rest : 24; } fl;
    u8 p10[0xa];
    u16 f1a;
    u8 p1c[4];
    s16 f20, f22, f24, f26, f28, f2a, f2c, f2e;
    s32 f30;
    u16 f34;
    u8 p36[0x4a - 0x36];
    u16 f4a;
    u8 p4c[0xc8 - 0x4c];
    struct { s32 b0 : 1, b1 : 1, rest : 30; } fc8;
    u8 pcc[0xf4 - 0xcc];
    void *ff4;
} G;
extern G *data_0212eea8;
extern s32 func_0208f200(void);
extern void func_ov000_01ffd06c(s32, s32, s32, s32);
extern void func_ov000_01ffd05c(s32);
extern s32 func_0208cafc(void *);
extern s32 func_0208ce30(void *);
extern void func_0208dfec(void *, void *);
extern void func_0208e49c(void *, void *);

void func_0208f614(void)
{
    s32 n;
    vu32 *g;
    vu16 *d;
    if (func_0208f200() == 0) return;
    if (data_0212eea8->fl.b0 == 0) return;
    func_ov000_01ffd06c(data_0212eea8->f24, data_0212eea8->f26, data_0212eea8->f34, 0);
    g = (vu32 *)0x4000440;
    g[0] = 3;
    g[5] = 0;
    g[0] = 2;
    func_ov000_01ffd05c(data_0212eea8->fc8.b0);
    d = (vu16 *)0x4000060;
    *d = (*d & ~0x3000) | 4;
    *(vu16 *)0x4000340 = 0;
    *d = (*d & ~0x3000) | 8;
    data_0212eea8->f28 = data_0212eea8->f20 - data_0212eea8->f24;
    data_0212eea8->f2c = data_0212eea8->f28 + 0x100;
    data_0212eea8->f2a = data_0212eea8->f22 - data_0212eea8->f26;
    data_0212eea8->f2e = data_0212eea8->f2a + 0xc0;
    data_0212eea8->fc8.b1 = 0;
    if (data_0212eea8->fl.b7 == 0 && data_0212eea8->f34 == 0) {
        if (data_0212eea8->f30 >= 0x1000) data_0212eea8->fc8.b1 = 1;
    }
    n = func_0208cafc((u8 *)data_0212eea8 + 0x20);
    if (data_0212eea8->f4a != 0) {
        s32 m = func_0208ce30((u8 *)data_0212eea8 + 0x20);
        if (m > n) n = m;
    }
    n++;
    func_ov000_01ffd05c(0);
    if (data_0212eea8->fl.b3 != 0 && data_0212eea8->f1a != 0) {
        g = (vu32 *)0x4000444;
        g[0] = 0;
        g[10] = 0x1000;
        g[10] = 0x1000;
        g[10] = 0x80000;
        g[11] = 0;
        g[11] = 0;
        g[11] = n;
        n++;
        func_0208dfec((u8 *)data_0212eea8 + 0x10, data_0212eea8->ff4);
        *(vu32 *)0x4000448 = 1;
    }
    if (data_0212eea8->fl.b2 != 0) {
        g = (vu32 *)0x4000444;
        g[0] = 0;
        g[10] = 0x1000;
        g[10] = 0x1000;
        g[10] = 0x80000;
        g[11] = 0;
        g[11] = 0;
        g[11] = n;
        func_0208e49c((u8 *)data_0212eea8 + 7, data_0212eea8->ff4);
        *(vu32 *)0x4000448 = 1;
    }
    data_0212eea8->fl.b7 = 0;
}
