#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_common_subs off
extern s32 func_020a370c(u32);
extern s32 func_020a3b14(u32);
extern s32 func_020a3f2c(u32);
extern void *func_020b4d38(void *);
extern u32 func_020b4de8(void *, u32, s32);
extern u32 func_020b4db4(void *, u32, s32);
extern void func_020b4d90(void *);
extern void func_02009594(void *, s32, s32);
extern s32 func_02084a98(u32);
extern void func_02084af8(u32, u32, s32);
extern s32 func_020caed0(u32);
extern void func_020cad6c(u32, s32);
extern u32 func_02094160(u32);
extern u32 func_020a48b0(u32);
extern void func_02099e50(u32, u32);
extern u32 func_0201d63c(void);
extern u32 func_0201d65c(void);
extern void func_02006be8(void *, u32, u32);
extern u32 func_0201fe38(void *);
extern s32 func_0201fea0(u32);
extern u32 func_0201f134(u32, s32, s32, s32);
extern void func_0201ff60(u32, u32, s32);
extern u32 func_0201fce4(u32, void *, u32, s32);
extern u32 func_02098ea4(u32);
extern s32 func_020a2aac(u32);
extern void func_020a2a64(u32);
extern void func_020a2a08(u32);
extern void func_020a4ed4(u32, u32);
extern s32 func_020a5268();
extern void func_020a512c(u32);
extern u32 func_0206d710(u32, u32, u32, u32);
extern u16 *func_0206d78c(u32);
extern void func_0206d758(u32, void *);
extern void func_020a3a70(void);
extern s32 func_020cbab8(void);
extern void func_020cb968(u32, u32);
extern s32 func_020e19a0(u32, void *, s32);
extern u32 func_020e502c(u32, void *);
extern void func_020b278c(void *, s32, s32, u32, u32);
extern void func_020b25c8(void *);
extern void func_020e3a78(void *);
extern void func_020e3eec(void *);
extern s32 func_020e3a70(void);
extern u32 data_021316c0[];
extern u32 data_021316b4[];
extern u32 data_0211e0f8[];
extern u32 data_0211b170[];

typedef struct { u8 type; u8 b1; u8 b2; u8 b3; u32 f4; } Ent;
typedef struct { u8 count; u8 pad[3]; Ent *ents; u32 f8; u32 fc; } Blk;
typedef struct { u8 type; u8 state; u8 b2; u8 g0 : 1; u8 g1 : 1; u8 g2 : 6; u32 f4; u32 f8; u32 fc; } E;
typedef struct { u8 a; u8 b; u8 c; u8 d; u32 f4; } S5;
typedef struct { u32 f0; u16 h4; u8 b6; u8 lo : 4; u8 hi : 4; } S12;
typedef struct {
    u8 pad0[0x7c]; u32 f7c; u32 pad80; u8 b84; u8 b85; u8 pad86[2]; u32 f88; u32 f8c; u32 f90; E e[1];
} O;

s32 func_020e40bc(O *op, u32 *mp) {
    O *o = op;
    u32 *m = mp;
    switch (m[0]) {
    case 1: {
        Blk *p = (Blk *)m[1];
        s32 i;
        s32 b;
        s32 a = 0;
        void *pool;
        u8 xbuf[0x40];
        u8 buf98[0x40];
        Ent *r6;
        u8 buf58[0x40];
        u8 buf18[0x40];
        u32 bufd8[20];
        o->b84 = a;
        o->f7c = p->f8;
        b = a;
        o->f88 = p->fc;
        *(u32 *)((u8 *)o + 0x80) = a;
        o->f8c = a;
        i = a;
        o->f90 = a;
        r6 = p->ents;
        goto cond1;
    body1:
        switch (r6->type) {
        case 0: case 1:
            goto found;
        case 2:
            switch (func_020a370c(r6->f4)) { case 0: goto found; }
            goto next1;
        case 15:
            if (func_020a3b14(r6->f4) != 0) {
            found:
                b = 1;
                goto after1;
            }
            break;
        default:
            break;
        }
    next1:
        i++;
        r6++;
    cond1:
        if (i < p->count) goto body1;
    after1:
        if (b != 0) pool = func_020b4d38(o);
        r6 = p->ents;
        i = 0;
        o->b85 = 0;
        goto cond2;
    body2:
        {
            E *base = o->e;
            u32 n = o->b85;
            E *q = base + n;
            func_02009594(q, 0, 0x10);
            base[n].type = r6->type;
            q->b2 = r6->b1;
            q->f4 = r6->f4;
            switch (r6->type) {
            case 0: case 1:
                q->f8 = func_020b4de8(pool, r6->f4, 2);
                q->state = 2;
                o->b85++;
                break;
            case 2:
                q->f8 = func_020a370c(r6->f4);
                if (q->f8 != 0) {
                    if (func_020a3f2c(q->f8) != 0) q->state = 0;
                    else q->state = 1;
                } else {
                    q->f8 = func_020b4db4(pool, r6->f4, 3);
                    q->state = 2;
                }
                o->b85++;
                break;
            case 3: {
                s32 r = func_02084a98(r6->f4);
                switch (r) {
                case 0: {
                    u32 s = r6->b1;
                    if (s == 0xff) s = 8;
                    func_02084af8(s, r6->f4, 1);
                    q->state = 2;
                    break;
                }
                case 1:
                    q->state = 1;
                    break;
                case 2:
                    q->state = 0;
                    break;
                }
                q->f8 = 0;
                o->b85++;
                break;
            }
            case 4: {
                u32 st;
                if (func_020caed0(r6->f4) != 0) {
                    st = 1;
                } else {
                    func_020cad6c(r6->f4, -1);
                    st = 2;
                }
                q->state = st;
                q->state = st;
                q->f8 = 0;
                o->b85++;
                break;
            }
            case 5: {
                S5 *s = (S5 *)r6->f4;
                u32 c;
                switch (s->a) {
                case 0:
                    c = s->b != 0 ? 1 : 0;
                    func_02099e50(func_020a48b0(func_02094160(s->f4 & 0xff)), c);
                    break;
                case 1:
                    c = s->b != 0 ? 1 : 0;
                    func_02099e50(func_020a48b0(s->f4), c);
                    break;
                }
                q->f8 = 0;
                q->state = 2;
                o->b85++;
                break;
            }
            case 6: {
                u32 k = (u16)r6->f4;
                if (k < 3) {
                    if (data_021316c0[k] == 0) {
                        u32 sz;
                        s32 n2;
                        u32 s;
                        func_02006be8(buf98, data_0211e0f8[k], func_0201d63c());
                        q->fc = func_0201fe38(buf98);
                        n2 = func_0201fea0(q->fc);
                        s = r6->b1;
                        if (s == 0xff) s = 6;
                        data_021316c0[k] = func_0201f134(s, n2 >= 0 ? n2 : -n2, 5, 1);
                        func_0201ff60(q->fc, data_021316c0[k], n2);
                        data_021316b4[0] |= 1 << k;
                        q->state = 2;
                    } else {
                        if (data_021316b4[0] & (1 << k)) q->state = 1;
                        else q->state = 0;
                    }
                } else {
                    u32 hi = (u16)(r6->f4 >> 16);
                    u32 r5 = 0;
                    u8 *nm;
                    s32 n2;
                    u32 s;
                    switch (k) {
                    case 3:
                        r5 = data_021316b4[3];
                        func_02006be8(buf58, data_0211e0f8[3], func_0201d63c());
                        nm = buf58;
                        break;
                    case 4:
                        r5 = data_021316b4[4];
                        func_02006be8(buf58, data_0211e0f8[4], func_0201d63c());
                        nm = buf58;
                        break;
                    case 5:
                        r5 = data_021316b4[5];
                        func_02006be8(buf58, data_0211e0f8[5], func_0201d63c());
                        nm = buf58;
                        break;
                    }
                    q->fc = func_0201fce4(r5, nm, hi, 1);
                    n2 = func_0201fea0(q->fc);
                    s = r6->b1;
                    if (s == 0xff) s = 6;
                    q->f8 = func_0201f134(s, n2 >= 0 ? n2 : -n2, 5, 1);
                    func_0201ff60(q->fc, q->f8, n2);
                    q->state = 2;
                }
                o->b85++;
                break;
            }
            case 7: {
                u32 nm = q->f4;
                s32 n2;
                u32 s;
                func_02006be8(buf18, nm, func_0201d65c());
                q->fc = func_0201fe38(buf18);
                n2 = func_0201fea0(q->fc);
                s = r6->b1;
                if (s == 0xff) s = 5;
                q->f8 = func_0201f134(s, n2 >= 0 ? n2 : -n2, 5, 1);
                func_0201ff60(q->fc, q->f8, n2);
                q->state = 2;
                o->b85++;
                break;
            }
            case 8:
                q->f8 = func_02098ea4(q->f4);
                q->state = 2;
                o->b85++;
                break;
            case 9: {
                u32 j;
                if (func_020a2aac(q->f4) != 0) {
                    q->state = 1;
                } else {
                    j = 0;
                    goto c9a;
                b9a:
                    if (q->f4 == data_0211b170[j]) goto d9a;
                    j++;
                c9a:
                    if (j < 3) goto b9a;
                d9a:
                    if (j < 3) {
                        j = 0;
                        goto c9b;
                    b9b:
                        {
                            u32 v = data_0211b170[j];
                            if (func_020a2aac(v) != 0) {
                                q->fc = v;
                                func_020a2a64(v);
                                goto d9b;
                            }
                        }
                        j++;
                    c9b:
                        if (j < 3) goto b9b;
                    }
                d9b:
                    func_020a2a08(q->f4);
                    q->state = 2;
                }
                q->f8 = 0;
                o->b85++;
                break;
            }
            case 10: {
                u32 v = q->f4;
                u32 s = r6->b1;
                u32 lo = (u16)v;
                u32 hi = (u16)(v >> 16);
                if (s == 0xff) s = 5;
                switch (lo) {
                case 0:
                    func_020a4ed4(hi, s);
                    q->state = 2;
                    break;
                case 1:
                    if (func_020a5268(hi) != 0) {
                        q->state = 1;
                    } else {
                        func_020a512c(s);
                        q->state = 2;
                    }
                    break;
                }
                o->b85++;
                break;
            }
            case 11:
                if (a != 0 || q->f4 == 0) {
                    q->type = 0x10;
                    q->state = 0;
                } else {
                    q->g0 = 0;
                    if (func_020a5268() == 0) {
                        func_020a512c(5);
                        q->g0 = 1;
                    }
                    a = 1;
                    q->g1 = 1;
                    q->state = 2;
                    o->b85++;
                }
                break;
            case 12: {
                S12 *s = (S12 *)q->f4;
                u32 f0 = s->f0;
                q->f8 = func_0206d710(f0, s->h4, s->lo, s->b6);
                if (s->hi == 1) {
                    u16 *h = func_0206d78c(q->f8);
                    h[0x10] = 0;
                    h[0x11] = 0;
                    h[0x12] = 0;
                    func_0206d758(q->f8, func_020e3a70);
                }
                q->f4 = f0;
                q->state = 2;
                o->b85++;
                break;
            }
            case 13:
                if (func_020cbab8() != 0) {
                    q->state = 1;
                } else {
                    if (r6->b1 == 0xff) func_020cb968((u16)r6->f4, 7);
                    else func_020cb968((u16)r6->f4, r6->b1);
                    q->state = 2;
                }
                q->f8 = 0;
                o->b85++;
                break;
            case 15: {
                s32 cnt = func_020e19a0(r6->f4, bufd8, 20);
                E *b2 = o->e;
                s32 j = 0;
                goto c15;
            b15:
                {
                    u32 idx = o->b85;
                    u32 x;
                    b2[idx].type = 2;
                    x = func_020a370c(bufd8[j]);
                    q = b2 + idx;
                    q->f8 = x;
                    if (x != 0) {
                        if (func_020a3f2c(x) != 0) q->state = 0;
                        else q->state = 1;
                    } else {
                        q->f8 = func_020b4db4(pool, bufd8[j], 3);
                        q->state = 2;
                    }
                    o->b85++;
                    j++;
                }
            c15:
                if (j < cnt) goto b15;
                break;
            }
            case 16:
                q->state = 0;
                q->f8 = 0;
                o->b85++;
                break;
            default:
                break;
            }
            if (q->type < 14 && q->state == 2) o->f8c |= 1 << q->type;
            r6++;
            i++;
        }
    cond2:
        if (i < p->count) goto body2;
        if (b != 0) func_020b4d90(pool);
        func_020b278c(o, 0, 0, 0x100, 0xc0);
        func_020b25c8(o);
        func_020e3a78(o);
        break;
    }
    case 7: {
        s32 i = 0;
        goto c7;
    b7:
        {
            E *q = o->e + i;
            if (q->state == 2) {
                switch (q->type) {
                case 0: case 2:
                    q->state = 3;
                    break;
                case 1: {
                    u32 v = m[1];
                    if (v == 0) {
                        q->fc = func_020e502c(q->f8, o);
                        if (q->fc == 0) q->state = 3;
                    } else if (q->fc != 0) {
                        if (q->f8 == v) q->state = 3;
                    }
                    break;
                }
                }
            }
            i++;
        }
    c7:
        if (i < o->b85) goto b7;
        func_020e3a78(o);
        break;
    }
    case 8:
        func_020e3a78(o);
        break;
    case 2:
        func_020e3eec(o);
        break;
    default:
        break;
    }
    return 0;
}
