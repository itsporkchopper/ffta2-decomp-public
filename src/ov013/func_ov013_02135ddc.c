#include "types.h"

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u16 f14;
    u16 f16;
    u32 f18[45];
    u32 fcc[16];
    u32 f10c[16];
    u32 f14c;
    u16 f150;
} P;

typedef struct {
    u16 flag;
    u16 pad;
    P *p;
} G;

typedef struct {
    u16 f0;
    u8 pad[0xfe];
} E;

extern u32 func_02008b2c(void);
extern void func_02008b40(u32 v);
extern void func_0200ab20(void);
extern s32 func_0200ac78(s32 a, s32 b);
extern void func_02007b44(void *p, u32 n);
extern void func_02008ec4(u32 a, void *b, s32 c, u32 d);
extern void func_02007760(void *a, void *b, s32 c);
extern void func_02007b60(void *p, u32 n);
extern void func_02007788(void *a, void *b, s32 c);
extern void func_0200ac2c(s32 a, void *f);
extern void func_ov013_02136670(void);
extern void func_ov013_021362c4(void);
extern G data_ov013_0213f5c0;
extern u8 data_ov013_0213f5c8[];
extern u8 data_ov013_0213f5e8[];
extern E data_ov013_0213f660[];

#pragma opt_strength_reduction off

s32 func_ov013_02135ddc(u32 *a, u32 b, u32 c)
{
    u32 s = func_02008b2c();
    s32 i;
    if (data_ov013_0213f5c0.flag != 0) {
        func_02008b40(s);
        return 3;
    }
    if (a == 0) {
        func_02008b40(s);
        return 6;
    }
    if (b > 3) {
        func_02008b40(s);
        return 6;
    }
    if ((u32)a & 0x1f) {
        func_02008b40(s);
        return 6;
    }
    func_0200ab20();
    if (func_0200ac78(10, 1) == 0) {
        func_02008b40(s);
        return 4;
    }
    func_02007b44(a, c);
    func_02008ec4(b, a, 0, c);
    data_ov013_0213f5c0.p = (P *)a;
    a[0] = (u32)a + 0x200;
    data_ov013_0213f5c0.p->f4 = data_ov013_0213f5c0.p->f0 + 0x300;
    data_ov013_0213f5c0.p->fc = data_ov013_0213f5c0.p->f4 + 0x800;
    data_ov013_0213f5c0.p->f10 = data_ov013_0213f5c0.p->fc + 0x100;
    func_ov013_02136670();
    data_ov013_0213f5c0.p->f14 = b;
    data_ov013_0213f5c0.p->f14c = 0;
    data_ov013_0213f5c0.p->f150 = 0;
    i = 0;
    goto c1;
b1:
    data_ov013_0213f5c0.p->fcc[i] = 0;
    data_ov013_0213f5c0.p->f10c[i] = 0;
    i++;
c1:
    if (i < 16) goto b1;
    func_02007760(data_ov013_0213f5c8, data_ov013_0213f5e8, 10);
    i = 0;
    goto c2;
b2:
    data_ov013_0213f660[i].f0 = 0x8000;
    func_02007b60(&data_ov013_0213f660[i], 2);
    func_02007788(data_ov013_0213f5c8, &data_ov013_0213f660[i], 1);
    i++;
c2:
    if (i < 10) goto b2;
    func_0200ac2c(10, func_ov013_021362c4);
    data_ov013_0213f5c0.flag = 1;
    func_02008b40(s);
    return 0;
}
