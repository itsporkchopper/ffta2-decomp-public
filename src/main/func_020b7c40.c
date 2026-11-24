#pragma opt_lifetimes off
#include "types.h"

typedef struct {
    u32 a : 8;
    u32 b : 8;
    u32 c : 8;
    u32 d : 1;
    u32 e : 1;
    u32 rest : 6;
} W;

typedef struct { u16 id; u16 x; u32 y; } Ent;
typedef struct { u16 a; u16 b; } Out;

extern s32 Unit_GetProperty(s32 o, s32 n);
extern Ent *Mem_AllocFromHeap(s32 a, s32 b, s32 c, s32 d);
extern void Mem_Free(void *p);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern s32 func_020b6b4c(s32 a, void *p, s32 o, W *w);
extern s32 func_020b5110(s32 o);
extern u8 *Unit_GetAbilityProgressPointer(s32 a, s32 id, s32 x, s32 t, u32 *cnt, s32 z0, s32 z1);

static inline BOOL z6(s32 a) { return Unit_GetProperty(a, 6) == 0; }

s32 func_020b7c40(s32 a, s32 b, Out *out)
{
    Ent *buf;
    s32 hits;
    s32 flag;
    u16 i;
    u16 s1;
    u16 s2;
    W w;
    u32 n;
    s32 cnt;
    s32 t;
    u8 *p;
    s32 m;

    if (out != 0) {
        MI_CpuFill8(out, 0, 4);
    }
    if (z6(a)) {
        return 0;
    }
    buf = Mem_AllocFromHeap(8, 0x100, 2, 0);
    MI_CpuFill8(&w, 0, 4);
    w.d = 0;
    w.e = 0;
    w.b = 0;
    w.a = b;
    n = func_020b6b4c(0x20, buf, a, &w);
    s1 = 0;
    s2 = 0;
    hits = 0;
    flag = 0;
    if (func_020b5110(a) != 0) {
        if (b == 0x2c) {
            flag = 1;
        }
    }
    t = (u8)Unit_GetProperty(a, 6);
    i = 0;
    goto cond;
body:
    p = Unit_GetAbilityProgressPointer(a, buf[i].id, buf[i].x, t, &cnt, 0, 0);
    if (flag != 0) {
        s2 = s2 + cnt;
        s1 = s1 + cnt;
        if (p != 0) {
            if (*p & 0x80) {
                hits++;
            }
        }
    } else if (p != 0) {
        m = *p;
        if (m & 0x80) {
            hits++;
        }
        m = m & 0x7f;
        if (m > (s32)cnt) {
            m = cnt;
        }
        s2 = s2 + m;
        s1 = s1 + cnt;
    }
    i++;
cond:
    if (i < n) goto body;
    Mem_Free(buf);
    if (out != 0) {
        out->b = s1;
        out->a = s2;
    }
    return hits;
}
