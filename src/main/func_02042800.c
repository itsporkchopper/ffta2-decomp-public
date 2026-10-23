#include "types.h"

typedef struct {
    u8 pad0[0x94];
    u8 h94[4];
    u32 a98;
    u32 a9c;
    u32 aa0;
    u32 aa4;
    s32 aa8;
    s32 aac;
    s32 ab0;
    s32 ab4;
    s32 ab8;
    s32 abc;
    s32 n : 4;
    u32 f4 : 1;
    u32 f5 : 1;
    u32 f6 : 1;
} S;

extern S data_0212903c[];

typedef struct {
    u16 k;
    u16 p;
    u16 l;
    u16 r;
} N;

N *func_02042800(N *base, u32 key)
{
    N *p = base;
    for (;;) {
        if (p->k == key) {
            return p;
        }
        if (p->k < key) {
            if (p->l == 0xffff) {
                goto fail;
            }
            p = base + p->l;
        } else {
            if (p->r != 0xffff) {
                p = base + p->r;
                continue;
            }
            goto fail;
        }
    }
fail:
    return 0;
}
