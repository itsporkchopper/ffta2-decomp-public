#include "types.h"

typedef struct {
    s32 lo : 8;
    s32 pad : 16;
    s32 b24 : 1;
    s32 b25 : 1;
    s32 b26 : 1;
    s32 b27 : 1;
    s32 b28 : 1;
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

typedef struct {
    u16 h0;
    u16 h2;
} Range;

typedef struct {
    u16 h0;
    u8 pad[14];
} Ent;

typedef struct {
    u8 pad0[3];
    u8 b3;
    u8 pad4[4];
    u16 h8;
    u8 b10;
    u8 pad11[0x15];
    u32 w0 : 9;
    u32 b9 : 1;
    u32 w1 : 12;
    u32 b22 : 1;
    u32 b23 : 1;
    u32 w2 : 3;
    u32 b27 : 1;
} Rec;

extern void MI_CpuFill8(void *p, s32 v, u32 n);
extern u32 Unit_GetProperty(void *w, s32 k);
extern s32 func_020b6924(s32 n, Out *out, void *w, Fl *f);
extern s32 func_020b6a38(s32 n, Out *out, void *w, Fl *f);
extern Range *func_020cb02c(s32);
extern Ent *func_020cb190(s32 i);
extern Rec *AbilityData_GetRecord(s32 id);
extern s32 func_020b671c(void *w, s32 id, s32 a, Fl *f, s32 *out);
extern s32 func_020b63c0(void *w, u32 v, s32 a, s32 b);
extern s32 func_020b64e8(void *w, s32 k, s32 a, s32 b);
extern s32 Unit_TestFlagSafe(void *w, u32 v);
extern u8 func_020b7728(void *w, u32 id, s32 a);
extern u32 Unit_CalculateAbilityCost(void *w, u32 id);

static inline BOOL isz(void *r)
{
    return Unit_GetProperty(r, 6) == 0;
}

static inline BOOL c20(void *w)
{
    return (Unit_GetProperty(w, 8) & 0x20) != 0;
}

#pragma opt_common_subs off
s32 func_020b6b4c(s16 n, Out *out, void *w, Fl *f)
{
    Ent *e;
    Rec *rec;
    u32 cnt;
    s32 i;
    s32 s25;
    s32 s24;
    Range *t;
    s32 b1c; u8 b14; s32 b10; s32 b0c;

    cnt = 0;
    if (n <= 0) {
        return 0;
    }
    if (isz(w) || c20(w)) {
        return 0;
    }
    if (f->b26) {
        return func_020b6924(n, out, w, f);
    }
    if (f->b27) {
        return func_020b6a38(n, out, w, f);
    }
    if (out != 0) {
        MI_CpuFill8(out, 0, n << 3);
    }
    if (f->lo == 0) {
        return 0;
    }
    t = func_020cb02c(f->lo);
    s25 = f->b25;
    s24 = f->b24;
    i = t->h0;
    goto cond;
body:
    e = func_020cb190(i);
    if (cnt == n) goto done;
    b1c = 0;
    if (func_020b671c(w, e->h0, i, f, &b1c) == 0) goto next;
    rec = AbilityData_GetRecord(e->h0);
    if (e->h0 >= 1 && e->h0 <= 0x335) {
        if (func_020b63c0(w, rec->h8, s25, s24) == 0) {
            b1c = 1;
        }
        if (rec->b10 < 0xc) {
            if (func_020b64e8(w, rec->b10, s24, s25) == 0) {
                b1c = 1;
            }
        }
        if (rec->b27 && s24 != 0 && s25 != 0) {
            if (Unit_TestFlagSafe(w, 3) == 0) {
                b1c = 1;
            }
        }
    }
    b14 = 0;
    b10 = 0;
    b0c = 1;
    if (rec->b10 >= 0xc) {
        if (func_020b64e8(w, rec->b10, s24, s25) == 0) {
            b1c = 1;
        }
    }
    if (rec->b22) {
        b10 = 1;
        b14 = func_020b7728(w, e->h0, s25);
        if (b14 == 0 && !rec->b23) goto next;
        b0c = 0;
    } else if (rec->b3 != 0) {
        b14 = Unit_CalculateAbilityCost(w, e->h0) & 0xff;
        b10 = 1;
    }
    if (out != 0) {
        out[cnt].h0 = e->h0;
        out[cnt].h2 = i;
        out[cnt].v4 = b14;
        out[cnt].f0 = (rec->b3 != 0);
        out[cnt].f2 = b10;
        out[cnt].f1 = rec->b9;
        out[cnt].f3 = (rec->h8 == 0x87);
        out[cnt].f4 = b1c;
        out[cnt].f5 = b0c;
    }
    cnt = (u16)(cnt + 1);
next:
    i++;
cond:
    if (i <= t->h2) goto body;
done:
    return cnt;
}
