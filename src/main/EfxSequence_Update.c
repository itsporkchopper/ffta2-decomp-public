#include "types.h"
#pragma opt_common_subs off

typedef struct {
    u8 pad0;
    u8 f1;
    u8 f2[6];
    u8 f8;
    u8 f9;
    u8 pad[0xb];
    u8 f15;
    u8 pad16[2];
    s16 f18;
    s16 f1a[6];
    s16 f26;
    u8 pad28[4];
    void *p[16];
} S;
typedef struct {
    void *a[0x18];
    S *f60;
    s32 f64;
    s32 f68;
    s8 b0 : 1;
    s8 b1 : 1;
    s8 b2 : 1;
    s8 pad6c : 5;
    s8 f6d;
    s8 f6e;
    u8 pad6f;
    s32 f70;
    s32 f74;
} O;
typedef struct {
    u8 pad0[0x14];
    u8 b0 : 1;
    u8 pad1[0x13];
} Sub;
typedef struct {
    u8 pad0[3];
    u8 f3;
    u8 pad4[0x10];
    Sub *t[1];
} Tbl;
typedef struct {
    Tbl *f0;
    s16 f4;
    u8 pad6[6];
    s8 fc;
} E;
typedef struct {
    u8 pad0[0x10];
    u8 f10[0x1df];
    u8 f1ef;
    u8 pad1f0[2];
    u16 pad1f2_0 : 10;
    u16 f1f2_10 : 1;
    u16 pad1f2_11 : 5;
    u8 pad1f4[8];
    s32 f1fc;
    u8 pad200[4];
    void (*f204)(u32, u32, u32, u32);
    u32 f208;
    u8 pad20c[0x18];
    u32 f224;
} G;
extern O *data_02128f3c;
extern G *gEfxCurrentInstance;
extern struct { u32 f0; u32 f4; } *data_02128b80;
extern s32 func_0203a58c(void *, s32, s32);
extern s32 func_0202f804(s32, s32);
extern void func_020290fc(s32, s32);
extern void func_0203a24c(void *);
extern void Mem_FreeAny(void *);
extern void EfxSequence_StartUntaggedCommand(O *, void *, s32);
extern s32 func_02029e7c(s32);

#pragma opt_propagation off
#pragma opt_lifetimes off
s32 EfxSequence_Update(O *o, s32 dt)
{
    s32 k;
    s32 n;
    s32 c;
    s32 i;
    E *e;
    s32 h;
    s32 ret = 0;
    s32 sec;
    data_02128f3c = o;
    o->f68 = (o->f68 + dt) & 0x7fffffff;
    sec = o->f68 >> 12;
    i = 0;
    goto c0;
b0:
    {
        e = o->a[i];
        if (e != 0) {
            h = e->f4;
            c = e->fc;
            if (func_0203a58c(e, dt, i) == 0) {
                if (func_0202f804(h, (s8)c) == 0) {
                    n = e->f0->f3;
                    k = 1;
                    goto ck;
bk:
                    {
                        Sub *sb = e->f0->t[k];
                        if (sb != 0 && ((u8 *)sb)[1] == 1) {
                            if (sb->b0 == 1) {
                                func_020290fc(e->f4 | (((u8 *)sb)[0] << 8), e->fc);
                            } else {
                                func_020290fc(h, c);
                            }
                        }
                    }
                    k++;
ck:
                    if (k < n) goto bk;
                }
                if (((void **)data_02128f3c)[i] != 0) {
                    func_0203a24c(e);
                    Mem_FreeAny(e);
                    o->a[i] = 0;
                }
            } else {
                ret |= 1;
            }
        }
    }
    i++;
c0:
    if (i < 0x18) goto b0;
    if (gEfxCurrentInstance->f1f2_10) goto finish;
    {
        S *s = o->f60;
        if (s->f1 != 0 && s->f18 > o->f64) {
            if (s->f18 > sec) {
                ret |= 2;
            } else {
                EfxSequence_StartUntaggedCommand(o, s->p[s->f1], -1);
                ret |= 1;
            }
        }
    }
    i = 0;
    goto c1;
b1:
    {
        S *s = o->f60;
        u8 *q2 = (u8 *)s + 2;
        u32 k = q2[i];
        if (k != 0 && s->f1a[i] > o->f64) {
            if (s->f1a[i] <= sec) {
                EfxSequence_StartUntaggedCommand(o, s->p[k], -1);
                if (i == 0) gEfxCurrentInstance->f1fc = o->f6e - 1;
                ret |= 1;
            } else {
                ret |= 2;
            }
        }
    }
    i++;
c1:
    if (i < 6) goto b1;
    if (o->b1) {
        i = 0;
        goto c2;
b2:
        if (o->a[i] != 0) goto finish;
        i++;
c2:
        if (i < 0x18) goto b2;
        return 0;
    }
    if (ret != 0 || o->b0) {
        if (ret > 1 || o->f60->f15 == 0 || o->f6d != gEfxCurrentInstance->f1ef) goto b4c;
    }
L2:
    i = 0;
    goto c3;
b3:
    if (o->a[i] != 0) goto finish;
    i++;
c3:
    if (i < 0x18) goto b3;
    if (data_02128b80->f4 != 0) goto finish;
    {
        S *s = o->f60;
        if (s->f8 != 0) {
            EfxSequence_StartUntaggedCommand(o, s->p[s->f8], -1);
            o->b1 = 1;
            goto finish;
        }
        return 0;
    }
b4c:
    if (o->f6d != 0) {
        o->f74 += dt >> 12;
        if (o->f74 < o->f70) goto finish;
        o->f74 -= o->f70;
    } else {
        if (!o->b0) goto finish;
        {
            S *s = o->f60;
            if (s->f26 <= o->f64) goto finish;
            if (s->f26 > sec) goto finish;
        }
    }
    if (o->f60->f9 == 0) goto finish;
    for (;;) {
        if (func_02029e7c(o->f6d) != -1) {
            s32 idx = o->f6d;
            s32 nxt = idx + 1;
            G *g = gEfxCurrentInstance;
            u32 mask;
            s32 sh;
            u32 fb;
            sh = (u8)nxt - 1;
            mask = g->f224;
            /* mwcc emits ARM register shifts: counts32..255 (including low-byte255) test zero. */
            if (((mask & (1 << sh)) >> sh) != 0) {
                s32 cnt;
                void (*fn)(u32, u32, u32, u32) = g->f204;
                if (fn != 0) {
                    cnt = g->f1ef;
                    fb = g->f10[idx];
                    if (cnt == 1 || idx == cnt - 1) {
                        fn((*(G *volatile *)&gEfxCurrentInstance)->f208, fb, 0, cnt - 1);
                    } else {
                        fn(g->f208, fb, g->f10[nxt], idx);
                    }
                }
                o->f74 = o->f74 + (o->f70 - 0x28);
            } else {
                EfxSequence_StartUntaggedCommand(o, o->f60->p[o->f60->f9], idx);
            }
            o->f6d++;
            goto finish;
        }
        o->f6d++;
        if (o->f6d == gEfxCurrentInstance->f1ef) goto L2;
    }
finish:
    o->f64 = sec;
    return 1;
}
