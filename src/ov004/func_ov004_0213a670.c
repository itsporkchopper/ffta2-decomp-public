#include "types.h"
#pragma opt_propagation off

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G data_ov004_0213e0c8;
typedef struct { s32 f0; s32 f4; s32 f8; s32 fc; s32 f10; } S;
typedef struct { u32 pad[2]; S *s; void (*cb)(int); } A;

extern int func_ov004_0213a650(int, int);
extern int func_0201de00(void *, void *, int, int, void *, int, int);
extern void func_0200157c(void *);
extern void func_020015a4(void *, void *, int, int, int);
extern void func_02001668(void *, void *, int, int, int);
extern int func_02027de8(int);

void func_ov004_0213a670(A *arg)
{
    u8 mat[48];
    int h;
    int x;
    S *s = arg->s;
    int y;

    h = func_0201de00(func_ov004_0213a650, data_ov004_0213e0c8.p + 0x198 + 0xc00, 0x2000, s->fc, mat, 0, 0);
    x = (s32)((u32)s->f0 << 12) / 100;
    y = (s32)(0u - ((u32)s->f4 << 12)) / 100;
    for (;;) {
        func_0200157c(mat);
        func_020015a4(mat, mat, x, y, -100);
        func_02001668(mat, mat, 0x1000, 0x1000, 0x1000);
        if (func_02027de8(h) == 0) break;
        arg->cb(1);
    }
    s->f8 = 0;
    if (s->fc == 2) {
        int off = (s32)((u32)s->f10 * 0x118u);
        u8 *base = data_ov004_0213e0c8.p + 0x120;
        u8 *c = *(u8 **)(base + off);
        int v = *c + 1;
        if (v > 0xff) v = 0xff;
        *(volatile u8 *)c = v;
    }
}
