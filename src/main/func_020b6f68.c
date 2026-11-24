#include "types.h"

typedef struct {
    s32 lo : 8;
    s32 pad : 16;
    s32 b24 : 1;
    s32 b25 : 1;
} Fl;

typedef struct {
    u16 h0;
    u16 h2;
    u8 v4 : 8;
    u8 f0 : 1;
    u8 f1 : 1;
    u8 f2 : 1;
    u8 f3 : 1;
    u8 f4 : 1;
    u8 f5 : 1;
    u8 pad5 : 2;
    u8 pad6[2];
} Out;

extern void MI_CpuFill8(void *p, s32 v, u32 n);
extern u32 Unit_GetProperty(void *w, s32 k);
extern s32 Unit_TestFlagSafe(void *w, u32 v);
extern s32 Unit_GetDataProperty(void *w, s32 k);
extern s32 func_020b5110(void *w);
extern s32 func_020bc1e8(void *w);
extern s32 func_020b6b4c(s32 n, Out *out, void *w, Fl *f);

static inline BOOL isz(void *r)
{
    return Unit_GetProperty(r, 6) == 0;
}

static inline BOOL c20(void *w)
{
    return (Unit_GetProperty(w, 8) & 0x20) != 0;
}

static inline BOOL c1(void *w)
{
    return (Unit_GetProperty(w, 8) & 1) != 0;
}

static inline BOOL c4(void *w)
{
    return (Unit_GetProperty(w, 8) & 4) != 0;
}

#pragma opt_propagation off
u16 func_020b6f68(s32 n, Out *out, void *w, Fl *f)
{
    s32 v;
    s16 cnt = 0;
    s32 ok;
    s32 t;

    if (n <= 0) {
        return 0;
    }
    if (out != 0) {
        MI_CpuFill8(out, 0, n << 3);
    }
    if (isz(w) || c20(w)) {
        return 0;
    }
    v = Unit_TestFlagSafe(w, 0xa);
    ok = 1;
    if (!c1(w)) {
        if (!c4(w)) {
            ok = 0;
        }
    }
    if (ok == 0) {
        ok = f->b25;
    }
    if (Unit_GetDataProperty(w, 0x8f) != 0) {
        ok = 0;
        v = ok;
    }
    if (ok != 0 || v != 0) {
        if (f->b24) {
            if (Unit_TestFlagSafe(w, 0xb) == 0 && Unit_TestFlagSafe(w, 0x20) == 0) {
                out->h0 = 0x31f;
                out->h2 = 0;
                out->f1 = 1;
                cnt = cnt + 1;
                if (v != 0 && f->b24) {
                    return cnt;
                }
            }
        }
    }
    t = Unit_GetProperty(w, 0xa);
    if (t != 0) {
        f->lo = t;
        cnt = cnt + (s16)func_020b6b4c((s16)(n - cnt), out + cnt, w, f);
    }
    t = Unit_GetProperty(w, 0xb);
    if (t != 0) {
        if (f->b24 == 0 || func_020b5110(w) == 0) {
            f->lo = t;
            cnt = cnt + (s16)func_020b6b4c((s16)(n - cnt), out + cnt, w, f);
        }
    }
    if (func_020bc1e8(w) != 0) {
        f->lo = 0x56;
        cnt = cnt + (s16)func_020b6b4c((s16)(n - cnt), out + cnt, w, f);
    }
    return cnt;
}
