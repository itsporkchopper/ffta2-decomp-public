#include "types.h"

typedef struct T { u8 **p; } T;
typedef struct P5 { u8 pad[0x252]; u16 h; } P5;
typedef struct L {
    u8 pad0[0xd]; u8 b0d; u8 pad1[0x104 - 0xe]; s32 f104; u8 pad2[0x10a - 0x108]; u8 f10a; s8 f10b;
} L;
typedef struct K { u8 pad[0xd]; u8 b; } K;
extern T *data_02128b84;
extern T *data_02128b74;
extern K *data_02128f44;
extern L *EfxNode_Find(s32 a, s32 b, s32 c);
extern L *EfxNode_Create(void);
extern s32 func_0202dd74(L *l, P5 *p, u8 *q, s32 a, s32 b, s32 c, s32 d, s32 e);
extern void func_0202f6a8(s32 a, s32 b);
extern s32 func_ov000_01ffed38(P5 *p, s32 n);
extern void func_0202ed64(L *l, s32 t, s32 s);

u32 func_0202fac0(s32 idx, s32 a, s32 r2, s32 r3, s32 s0, s32 s1, s32 s2)
{
    L *l;
    P5 *p5;
    u8 *q;
    s32 i;
    s32 n;
    p5 = (P5 *)data_02128b84->p[idx];
    if (p5 == 0) return 0;
    if (p5->h == 0) return 0;
    if (a == 0) return 0;
    q = data_02128b74->p[a];
    if (q == 0) return 0;
    l = EfxNode_Find(s0, s1, idx);
    if (l == 0) {
        l = EfxNode_Create();
        if (l == 0) return 0;
        if (func_0202dd74(l, p5, q, r2, r3, s0, s1, s2) == 0) return 0;
        func_0202f6a8(s0, l->f10b);
    }
    l->f104 = s2;
    l->f10a = data_02128f44->b;
    n = func_ov000_01ffed38(p5, r3 >> 12);
    i = 0;
    goto c;
b:
    func_0202ed64(l, r3, s2);
    i++;
c:
    if (i < n) goto b;
    return l->b0d;
}
