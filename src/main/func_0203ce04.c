#include "types.h"
#pragma opt_loop_invariants off
typedef struct T {
    u8 pad0[0xc]; u32 fc; u8 pad1[0xc]; void *f18; u8 pad2[0x2]; u16 arr[1];
} T;
typedef struct {
    u8 pad[0x3dc0];
    void *f3dc0; void *f3dc4; u8 pad2[8]; void *f3dd0; u8 pad3[8]; void *(*f3ddc)(u32);
} C;
typedef struct { u8 pad[0x1c]; u16 arr[0x20]; s16 n; u8 b5e; } U;
extern BOOL func_0203cbb4(void *c, u32 a, u32 b, s32 j, s32 i);
extern void *func_02041624(void *l, u32 k);
extern void func_0203cc04(void *r, void *c, u32 a);
extern void *func_020415a0(void *l, void *n);
extern void func_02009594(void *p, s32 v, s32 n);
void func_0203ce04(C *c, u32 a, u32 b, s32 flag, s32 g)
{
    s32 j;
    s32 i;
    s32 found;
    void *r;
    U *t;
    s32 s;
    found = 0;
    i = 0;
    goto ocond;
obody:
    j = 0;
    goto icond;
ibody:
    if (func_0203cbb4(c, a, b, j, i)) {
        r = func_02041624(c->f3dc0, i | (((j & 3) << 4) | (b << 8)) | (a << 16));
        if (r != 0) {
            func_0203cc04(r, c, a);
            found = 1;
        }
    }
    j++;
icond:
    if (j < 2) goto ibody;
    i++;
ocond:
    if (i < 4) goto obody;
    if (found == 1) return;
    t = func_02041624(c->f3dd0, a);
    if (t == 0) {
        t = c->f3ddc(0x78);
        func_02009594(t, 0, 0x78);
        *(u32 *)((u8 *)t + 0xc) = a;
        c->f3dd0 = func_020415a0(c->f3dd0, t);
    }
    s = t->n;
    t->n = s + 1;
    t->arr[s] = b;
    t->b5e = (flag != 0);
    t->b5e = t->b5e | (u8)(g != 0 ? 2 : 0);
}
