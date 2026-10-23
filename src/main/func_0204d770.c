#include "types.h"
#pragma opt_lifetimes off
#pragma opt_propagation off

#define U8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define S8(p, o) (*(s8 *)((u8 *)(p) + (o)))
#define U16(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define S16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define U32(p, o) (*(u32 *)((u8 *)(p) + (o)))
#define S32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define PTR(p, o) (*(void **)((u8 *)(p) + (o)))

typedef struct Ent { s32 kind; s16 x; u8 b2a; u8 b2b; } Ent;
typedef struct Y {
    u8 *p0; s16 f4; u8 pad6[2]; void *f8; void *fc; s32 f10; u8 pad14[8]; s32 f1c; u8 cnt;
    u8 pad21[3]; Ent e[1];
} Y;

extern s32 func_0204a954(s32 c);
extern s32 func_0204a968(s32 c, s32 k);
extern s32 func_0204a984(s32 c);
extern u32 func_0204a9a0(u8 *p);
extern u8 *func_020fa2ac(u32 v, s32 *out);
extern u32 func_0204ab30(u8 *s);
extern s32 func_020ca6e0(s32 v);
extern s32 func_02002cc0(s32 a, s32 b);
extern u32 *func_020a0c74(void);
extern void func_02009594(void *p, s32 v, s32 n);
extern void func_02009650(void *src, void *dst, s32 n);
extern void *func_02086094(s32 n);
extern void func_0208610c(void *p);
extern s32 func_02085414(void *p, s32 v);
extern void func_0204abc8(void *a, void *b);
extern s32 func_0204c7f0(void *p);
extern s32 func_0204c840(void *p);
extern void func_0204ccb4(s32 id, s32 v);
extern void func_0204ca68(s32 id, s32 i, s32 d);
extern void func_0204c9c8(void *ids, s32 n, s32 x, s32 y);
extern void func_0204c918(void *ids, s32 n, s32 x, s32 y);
extern void func_020ca730(s32 v);
extern void func_0204d6dc(s32 id, s32 v);

void func_0204d770(void *x, Y *y, u8 *s, u32 len)
{
    u8 buf92[0x3e];
    s16 id3c;
    u8 buf54[0x3e];
    s32 st[8];
    u8 big[0x2d0];
    u8 cnt;
    u8 *p;
    u32 i;
    u32 r7;
    s32 v6 = 0;
    s32 a28 = 0, n24 = 0, f20 = 0, f1c = 0, f18 = 0, f14 = 0, f10 = 0, i2c = 0, c0 = 0;
    u8 *s0 = s;
    p = s;
    goto outer_cond;
outer_body:
    cnt = 0;
    goto inner_cond;
inner_body:
    if (func_0204a954(*p) == 0) goto plain;
    r7 = func_0204a9a0(p);
    switch (func_0204a984(*p)) {
    case 2: y->f10 = 2; break;
    case 3: y->f10 = 1; break;
    case 4:
        if (r7 == 0) y->f1c = 0;
        else if (r7 == 1) y->f1c = 1;
        break;
    case 5: v6 = r7; break;
    case 7:
        U32(x, 0x19c) = func_020ca6e0(1);
        U8(y, 0xa4) = (r7 >> 4) + 2;
        U8(y, 0xa5) = func_02002cc0(r7, 0x10);
        f20 = 1;
        f1c = S8(y, 0xa4);
        c0 = (u8)(c0 + 1);
        break;
    case 8:
        if (r7 == 1) U8(y, 0xa7) = U8(y, 0xa4) - f1c;
        f1c = (s8)(f1c - 1);
        c0 = (u8)(c0 + 1);
        goto inner_exit;
    case 10: {
        s32 o40 = 0;
        u8 *t = func_020fa2ac(r7, &o40);
        u32 cn;
        if (t == 0) break;
        if (U32(x, 0x198) == 0) U32(x, 0x198) = o40;
        cn = func_0204ab30(t);
        for (i = 0; i < cn; i++) {
            buf92[cnt] = t[i];
            ((s32 *)big)[cnt] = v6;
            if (y->f1c == 0) {
                if (((*func_020a0c74()) >> 1 & 1) == 1) buf54[cnt] = 2;
                else buf54[cnt] = 0;
            } else if (y->f1c == 1) {
                buf54[cnt] = 0;
            }
            cnt = cnt + 1;
        }
        break;
    }
    case 11: goto plain;
    case 12:
        y->e[y->cnt].kind = 12;
        y->e[y->cnt].x = -r7;
        y->e[y->cnt].b2a = i2c;
        y->e[y->cnt].b2b = cnt;
        y->cnt = y->cnt + 1;
        break;
    case 13:
        y->e[y->cnt].kind = 13;
        y->e[y->cnt].x = r7;
        y->e[y->cnt].b2a = i2c;
        y->e[y->cnt].b2b = cnt;
        y->cnt = y->cnt + 1;
        break;
    case 15:
        y->e[y->cnt].kind = 15;
        y->e[y->cnt].x = r7 + 1;
        y->e[y->cnt].b2a = i2c;
        y->e[y->cnt].b2b = cnt;
        y->cnt = y->cnt + 1;
        break;
    case 6:
    case 9:
    case 14:
        if (func_0204a984(*p) == 14) f18 = 1;
        y->e[y->cnt].kind = func_0204a984(*p);
        y->e[y->cnt].x = r7;
        if (cnt != 0) {
            y->e[y->cnt].b2a = i2c;
            y->e[y->cnt].b2b = cnt - 1;
        } else if (n24 == 0) {
            y->e[y->cnt].b2a = 0;
            y->e[y->cnt].b2b = 0;
        } else {
            y->e[y->cnt].b2a = (u8)(i2c - 1);
            y->e[y->cnt].b2b = (u8)(n24 - 1);
        }
        y->cnt = y->cnt + 1;
        break;
    default:
        break;
    }
    p += 2;
    goto inner_cond;
plain:
    buf92[cnt] = *p;
    ((s32 *)big)[cnt] = v6;
    if (y->f1c == 0) {
        if (((*func_020a0c74()) >> 1 & 1) == 1) buf54[cnt] = 2;
        else buf54[cnt] = 0;
    } else if (y->f1c == 1) {
        buf54[cnt] = 0;
    }
    if (func_0204a968(*p, 11) != 0) {
        cnt = cnt + 1;
        buf92[cnt] = p[1];
        ((s32 *)big)[cnt] = v6;
        if (y->f1c == 0) {
            if (((*func_020a0c74()) >> 1 & 1) == 1) buf54[cnt] = 2;
            else buf54[cnt] = 0;
        } else if (y->f1c == 1) {
            buf54[cnt] = 0;
        }
    }
    if (func_0204a954(*p) != 0) p++;
    p++;
    cnt = cnt + 1;
inner_cond:
    if (func_0204a968(*p, 0) != 0) goto inner_exit;
    if (func_0204a968(*p, 1) == 0) goto inner_body;
inner_exit:
    if (cnt != 0) {
        n24 = cnt;
        buf92[cnt] = 0;
        id3c = -1;
        func_02009594(big, 0, 0x160);
        U32(big, 8) = a28;
        U8(big, 0x150) = 0x1f;
        func_0204abc8(buf92, big);
    }
    if (func_0204a968(*p, 1) != 0) {
        /* wrap-up of a run of text */
        p += 2;
    } else {
        if (func_0204a954(*p) != 0) p++;
        i2c = i2c + 1;
        p++;
    }
outer_cond:
    if ((u32)(p - s0) <= len) goto outer_body;
    if (f18 == 0) return;
    if (U32(x, 0xc) == 0) {
        for (i = 0; (s32)i < i2c + 1; i++) {
            if (i >= 3) return;
            if (S16(U32(y, 0), 0x354 + i * 2) != -1) func_0204d6dc(S16(U32(y, 0), 0x354 + i * 2), 0);
        }
    } else if (U32(x, 0xc) == 1) {
        for (i = 0; (s32)i < i2c + 1; i++) {
            if (i >= 10) return;
            if (S16(U32(y, 0), 0x354 + i * 2) != -1) func_0204d6dc(S16(U32(y, 0), 0x354 + i * 2), 0);
        }
    }
    (void)f14; (void)f10; (void)st; (void)id3c; (void)buf54;
}
