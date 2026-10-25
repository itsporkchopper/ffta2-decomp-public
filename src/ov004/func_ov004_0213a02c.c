#include "types.h"

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G data_ov004_0213e0c8;
typedef struct { u32 pad[3]; void (*cb)(int); } A;
typedef struct {
    u16 a;
    u16 b;
    u8 c;
    u8 d;
    u16 pad;
    s32 e;
} E;

extern int func_020e8b6c(void);
extern int func_020b28c4(u32);
extern int func_020b59a8(int, int, int);
extern void func_ov004_02139fd8(void);
extern int func_ov004_0213374c(u16, u16);
extern void func_ov004_0213398c(int, s16, s16, s16);
extern void func_ov004_0213399c(int, int);
extern void func_ov004_021338ec(int, int, int, int, int);
extern int func_ov004_02133978(int);

#pragma opt_strength_reduction off
void func_ov004_0213a02c(A *arg)
{
    E *e;
    int base;
    int i;
    int cls;
    int a;
    int b;
    int u;
    int off;
    int cnt;
    int hnd;

    e = (E *)(data_ov004_0213e0c8.p + 0xa10);
    func_ov004_02139fd8();
    base = func_020b28c4(*(u32 *)(data_ov004_0213e0c8.p + 0x34));
    i = 0;
    goto c1;
b1:
    cls = *(s8 *)(data_ov004_0213e0c8.p + i * 0x118 + 0x127);
    if (cls == 0x20) {
        a = func_020b59a8(1, 0, 0x57);
        b = func_020b59a8(1, 0, 0x53);
    } else {
        u = *(u8 *)(*(u8 **)(data_ov004_0213e0c8.p + 0x958) + cls * 0x30 + 0x2d);
        a = func_020b59a8(0, u, 0x58);
        b = func_020b59a8(0, u, 0x55);
    }
    hnd = func_ov004_0213374c(b, a);
    off = i * 12;
    *(s32 *)((u8 *)e + off + 8) = hnd;
    func_ov004_0213398c(hnd, (s16)(((u32)((u32)i + 1) << 31 >> 28) + 10), (s16)((u32)i * 0x1a + 0x22), (s16)((u32)i * 200 + (u32)base));
    func_ov004_0213399c(hnd, i + 0x15);
    func_ov004_021338ec(hnd, *(u16 *)((u8 *)e + off), 2, 0, 1);
    i++;
c1:
    if (i < func_020e8b6c()) goto b1;
    for (;;) {
        cnt = 0;
        i = 0;
        goto c2;
b2:
        if (func_ov004_02133978(*(s32 *)((u8 *)(e + i) + 8)) == 1) cnt++;
        i++;
c2:
        if (i < func_020e8b6c()) goto b2;
        if (cnt == func_020e8b6c()) break;
        arg->cb(1);
    }
}
