#include "types.h"

typedef struct {
    u32 w0, w1, w2, w3;
    u16 h4, h5;
    u8 b6, b7;
    u16 pad;
    u32 w6, w7;
    u32 f0 : 1;
    u32 f1 : 1;
    u32 f2 : 1;
    u32 f3 : 1;
} C;
typedef struct { u16 a; u16 b; u32 c; u32 h; } E;
typedef struct { s16 s; u16 pad; u32 pad4; u32 pad8; void (*fn)(int); } O;
typedef struct { u32 a; u32 b; u8 *p; } G;
extern G data_ov004_0213e0c8;
extern void func_ov004_02138c80(void);

extern void func_02084e74(u32, void *);
extern void func_02009594(void *, int, int);
extern int func_02054da8(C *, void *);
extern void func_0205370c(int);
extern int func_0205355c(int);
extern int func_020e8b6c(void);
extern int func_0201db30(int, void *, int, int);
extern void func_ov004_02133fb8(int);
extern void func_ov004_02139164(void);
extern void func_0208a55c(int, int, int);
extern int func_0208a5bc(void);
extern void func_ov004_0213cd34(int);
extern void func_ov004_0213af10(O *, int);
extern void func_ov004_02137d90(void);
extern void func_0201e80c(O *, int *, int);
extern void func_ov004_021338ec(u32, int, int, int, int);
extern int func_ov004_02133978(u32);
extern void func_ov004_02139840(O *, int, int);
extern void func_020e8964(O *, int);
extern void func_0201dcb8(int);

#pragma opt_strength_reduction off
void func_ov004_02138cfc(O *o, u32 id, int val)
{
    int h, t;
    u8 buf[16];
    C c;
    E *e = (E *)(data_ov004_0213e0c8.p + 0xa10);
    int i, j, cnt;

    func_02084e74((u16)id, buf);
    func_02009594(&c, 0, 0x24);
    c.w7 = 1;
    c.w0 = 1;
    c.h4 = 0x7fff;
    c.w1 = 0;
    c.w2 = 0;
    c.w6 = 0;
    c.h5 = 0x30;
    c.f3 = 1;
    c.f0 = 0;
    c.f1 = 0;
    h = func_02054da8(&c, buf);
    t = func_0201db30(6, func_ov004_02138c80, 0x800, o->s);
    func_ov004_02133fb8(1);
    func_ov004_02139164();
    o->fn(4);
    func_0208a55c(0, 0x10, 0);
    func_0205370c(h);
    for (;;) {
        if (func_0205355c(h) == 2) break;
        o->fn(1);
    }
    for (;;) {
        if (func_0208a5bc() != 0) break;
        o->fn(1);
    }
    func_ov004_0213cd34(0);
    func_ov004_0213af10(o, val);
    func_ov004_02137d90();
    func_0201e80c(o, &h, 0);
    i = 1;
    goto c1;
b1:
    {
        u8 *b = data_ov004_0213e0c8.p;
        int r = (*(s8 *)(b + 0x900 + 0x24) == *(s8 *)(b + i * 0x118 + 0x127)) ? 0x19 : 4;
        func_ov004_021338ec(e[i].h, (u16)r, 2, 0, 1);
    }
    i++;
c1:
    if (i < func_020e8b6c()) goto b1;
    for (;;) {
        cnt = 1;
        i = 1;
        goto c2;
b2:
        if (func_ov004_02133978(e[i].h) == 1) cnt++;
        i++;
c2:
        if (i < func_020e8b6c()) goto b2;
        if (cnt == func_020e8b6c()) break;
        o->fn(1);
    }
    func_ov004_02139840(o, 1, 0);
    func_020e8964(o, 1);
    func_0201dcb8(t);
}
