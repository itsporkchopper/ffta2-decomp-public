#include "types.h"
extern u32 data_ov004_0213dee4[];
extern s32 func_020a4120(void *a, void *b, u32 c);
extern u8 func_020a3828(s32 a, void *b, s32 c);

typedef struct {
    s16 a;
    s16 b;
    s8 c;
    u8 pad;
    s16 d;
    s32 e;
    u32 pad2;
    u8 data[1];
} S;

typedef struct {
    s16 a, b;
    s16 c;
    s8 d, e;
} Loc;

s32 func_ov004_02136a60(S *p, s32 unused, u8 *out, s32 idx)
{
    Loc l;
    u8 *q;
    s32 r, off;
    l.a = 0;
    l.b = p->a;
    l.c = p->b;
    off = p->e;
    q = p->data;
    l.d = p->c;
    l.e = 1;
    r = func_020a4120(&l, q, data_ov004_0213dee4[idx]);
    *out = func_020a3828(r, q + off, p->d);
    return r;
}
