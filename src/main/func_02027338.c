#include "types.h"

typedef struct O {
    u8 pad0[0x38];
    u8 f38[8];
    u8 f40[8];
    u8 pad1[0x88 - 0x48];
    u8 f88[0x1d0 - 0x88];
    u8 *owner;
    struct O *next;
    u8 pad2[0x1e8 - 0x1d8];
    u16 h1e8;
    u8 pad3[0x214 - 0x1ea];
    void *f214;
    u8 pad4[0x228 - 0x218];
    u32 f228_pad : 5;
    u32 b5 : 1;
    u32 b6 : 1;
    u32 b7 : 1;
} O;
typedef struct Reg { vu32 a; vu32 b; } Reg;
typedef struct Tab { O *tab[4]; } Tab;
extern O *data_021289f0[4];
extern struct { u8 pad[0x2a]; u16 h2a; u16 h2c; } data_021289e0;
extern void *data_021289d8;
extern void *data_021289dc;
extern void *data_02128f1c;
extern void *data_02128f34;
extern void *data_02128b64;
extern void *data_02128b84;
extern void *data_02128b74;
extern void *data_02128b60;
extern void *data_02128f30;
extern void *data_02128b80;
extern void func_02004c00(void *p);
extern void func_02001650(void *p, s32 a, s32 b, s32 c);
extern void func_02027a78(O *o);
extern void func_020391f4(void);

u32 func_02027338(s32 idx)
{
    O *n = data_021289f0[idx];
    O *nx;
    u8 *p;
    u8 buf[0x30];
    Reg *r = (Reg *)0x04000444;
    if (n == 0) return 0;
    if ((((data_021289e0.h2a & data_021289e0.h2c) >> (idx - 1)) & 1) == 0) return 0;
    goto test;
body:
    r->a = 0;
    nx = n->next;
    if (n->h1e8 != 0) goto next;
    if (n->b7 == 1) goto next;
    if (n->f214 != 0) func_02004c00(n->f214);
    if (n->b5 != 1 && n->b6 != 1) goto glob;
    if (n->b5 == 1 && n->b6 == 1) {
        func_02001650(buf, -0x1000, -0x1000, 0x1000);
    } else if (n->b5 == 1) {
        func_02001650(buf, -0x1000, 0x1000, 0x1000);
    } else if (n->b6 == 1) {
        func_02001650(buf, 0x1000, -0x1000, 0x1000);
    }
    func_02004c00(buf);
glob:
    p = n->owner;
    data_02128f1c = p + 0x10;
    data_02128b60 = (u8 *)n + 0x38;
    data_021289d8 = p;
    data_02128f34 = p + 0x1c;
    data_02128b64 = p + 0x220;
    data_02128b84 = p + 0x224;
    data_02128b74 = p + 0x228;
    data_02128f30 = (u8 *)n + 0x40;
    data_021289dc = n;
    data_02128b80 = (u8 *)n + 0x88;
    func_02027a78(n);
    func_020391f4();
next:
    n = nx;
    r->b = 1;
test:
    if (n != 0) goto body;
    return 1;
}
