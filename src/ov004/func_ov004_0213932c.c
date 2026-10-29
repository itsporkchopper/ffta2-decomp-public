#include "types.h"

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G data_ov004_0213e0c8;
typedef struct { u32 pad[3]; void (*fn)(int); } O;

extern s8 data_021318a6;
extern u16 data_02131cd4;
extern int data_02131ccc;
extern int data_02131cc8;

extern int func_020b1cfc(int, int, void *, int);
extern void func_0201eb08(void);
extern void func_020ca4ac(void);
extern void func_ov004_02136ad8(void);
extern void func_ov004_02134064(void);
extern void func_ov004_02133fb8(int);
extern void func_ov004_02133d98(int);
extern void func_ov004_02134178(int, int);
extern void func_ov004_0213cfc4(void);
extern void func_ov004_02139164(void);
extern void func_ov004_02139198(void);
extern void func_020e8964(O *, int);
extern u8 *func_020e89a0(void);
extern u32 func_020d0c50(u32);
extern u32 func_020e89b4(u32);
extern int func_020e8a70(int);
extern void func_02091a9c(int);
extern void func_02091b20(int);
extern int func_ov004_021392c0(O *, int);
extern int func_ov004_021387ac(O *, int, int);
extern void func_ov004_02139314(int);
extern int func_ov004_02138ad0(O *, int, int);
extern void func_020b274c(int, int);
extern void func_ov004_02134814(void);
extern void func_ov004_021390e0(O *, int, int);
extern void func_ov004_0213cda0(void);
extern void func_020b26d8(int);
extern int func_020b204c(int);
extern void func_ov004_02138768(void);
extern void func_ov004_02136634(int);
extern void func_ov004_021381f0(void);
extern void func_ov004_02138288(void);
extern void func_ov004_0213864c(void);

#pragma opt_lifetimes off
int func_ov004_0213932c(O *o)
{
    int h0, h1, h2;
    int r10, r4, hh;
    u8 *q;
    u8 *r5;
    int v;

    *(s32 *)(data_ov004_0213e0c8.p + 0x9ec) = 0;
    q = data_ov004_0213e0c8.p;
    v = *(s8 *)(q + *(s8 *)(q + 0x972) + 0xd8c);
    data_021318a6 = v;
    *(s32 *)(q + 0x60) = 0;
    h0 = func_020b1cfc(0, 0x7c, func_ov004_021381f0, 0);
    h1 = func_020b1cfc(0, 0x7c, func_ov004_02138288, 0);
    h2 = func_020b1cfc(0, 0x7c, func_ov004_0213864c, 0);
    func_0201eb08();
    func_020ca4ac();
    func_ov004_02136ad8();
    data_ov004_0213e0c8.p[0x971] = 1;
    for (;;) {
        if (*(s8 *)(data_ov004_0213e0c8.p + 0x970) != 0) break;
        o->fn(1);
    }
    func_ov004_02134064();
    func_ov004_02133fb8(1);
    func_ov004_02133d98(data_021318a6);
    func_ov004_02134178(*(s8 *)(data_ov004_0213e0c8.p + 0x972), *(s8 *)(data_ov004_0213e0c8.p + 0x973));
    func_ov004_0213cfc4();
    func_ov004_02139164();
    func_ov004_02139198();
    o->fn(4);
    func_020e8964(o, 0);
    r5 = func_020e89a0();
    for (;;) {
        q = data_ov004_0213e0c8.p;
        v = ((s8 *)(q + 0xd8c))[*(s8 *)(q + 0x972)];
        ((s8 *)(q + 0xd8c))[*(s8 *)(q + 0x972)] = 0;
        data_021318a6 = v;
        data_02131cd4 = v + 0xfa0;
        if (v == 0) {
            r10 = 1;
            break;
        }
        for (;;) {
            r10 = func_020e89b4(func_020d0c50(0x16));
            q = data_ov004_0213e0c8.p;
            data_02131ccc = *(s8 *)(q + 0x972) + 1;
            data_02131cc8 = *(s8 *)(q + 0x973);
            data_02131cd4 = data_021318a6 + 0xfa0;
            hh = *(u16 *)(r5 + data_021318a6 * 2 + 0x2c);
            func_02091a9c(hh);
            func_02091b20(1);
            r4 = func_ov004_021392c0(o, hh);
            { int t2 = r10; r10 = 0xac22; if (func_020e8a70(t2) != 0) r10 = 0xac23; }
            r10 = func_ov004_021387ac(o, r10, 0x10);
            func_ov004_02139314(r4);
            if (r10 == 0) goto done;
            if (func_ov004_02138ad0(o, 0xac20, 0x20) == 0) break;
        }
        func_020e8964(o, 1);
        func_020b274c(h0, 0);
        func_020b274c(h1, 0);
        func_020b274c(h2, 0);
        *(s32 *)(data_ov004_0213e0c8.p + 0x9f0) = 1;
        func_ov004_02134814();
        func_ov004_021390e0(o, 0xac21, 0);
        *(s32 *)(data_ov004_0213e0c8.p + 0x9f0) = 0;
        func_020b274c(h0, 1);
        func_020b274c(h1, 1);
        func_020b274c(h2, 1);
        func_ov004_0213cda0();
        *(s32 *)(data_ov004_0213e0c8.p + 0x60) = 0;
        q = data_ov004_0213e0c8.p;
        *(s8 *)(q + 0x972) = *(s8 *)(q + 0x972) + 1;
        q = data_ov004_0213e0c8.p;
        v = *(s8 *)(q + 0x972);
        v = ((s8 *)((s32)q + 0xd8c))[v];
        if (v != 0) {
            data_021318a6 = v;
            data_ov004_0213e0c8.p[0x8d9c] = 1;
            func_ov004_02133d98(data_021318a6);
            func_ov004_02134178(*(s8 *)(data_ov004_0213e0c8.p + 0x972), *(s8 *)(data_ov004_0213e0c8.p + 0x973));
            func_ov004_0213cfc4();
            func_ov004_02139164();
            o->fn(4);
            func_020e8964(o, 0);
        }
    }
done:
    func_020e8964(o, 1);
    *(vu16 *)0x04000304 |= 0x8000;
    func_020b26d8(h0);
    func_020b26d8(h1);
    func_020b26d8(h2);
    for (;;) {
        if (func_020b204c(h0) != 0) break;
        o->fn(1);
    }
    for (;;) {
        if (func_020b204c(h1) != 0) break;
        o->fn(1);
    }
    for (;;) {
        if (func_020b204c(h2) != 0) break;
        o->fn(1);
    }
    func_ov004_02138768();
    func_ov004_02136634(data_021318a6);
    data_ov004_0213e0c8.p[0x96c] = 0;
    data_ov004_0213e0c8.p[0x96d] = 0;
    data_ov004_0213e0c8.p[0x96e] = 0;
    func_ov004_02134814();
    return r10;
}
