#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#include "types.h"

typedef struct { u16 a, b; } Pr;
typedef struct { u8 low : 4; u8 bit4 : 1; } FlagA1;
typedef struct { s32 a; s32 pad[4]; s32 b; } E;
typedef struct {
    u8 pad0[0x34];
    s32 h34;
    s32 h38;
    u8 pad1[0x60 - 0x3c];
    s32 cnt;
    u8 pad2[0x68 - 0x64];
    s32 sel;
    u8 pad3[0xcc - 0x6c];
    s32 lim;
    s32 tab[1];
    u8 pad4[0x954 - 0xd4];
    u8 *tbl;
    u8 pad5[0x96d - 0x958];
    s8 cur;
    s8 n;
    u8 flag;
    u8 pad6[0x972 - 0x970];
    s8 k;
    s8 k2;
    u8 pad7[0x9ac - 0x974];
    s32 stack[16];
    s32 sp;
    s32 f9f0;
    Pr pair[5];
    u8 pad8[0xa58 - 0xa08];
    E ents[32];
    u8 pad9[0xd58 - 0xd58];
    u8 pad10[0xd84 - 0xd58];
    s32 d84;
    u8 pad11[0xd8c - 0xd88];
    s8 sa[5];
    s8 sb[5];
} D;
typedef struct { u8 *p; u32 b; D *d; } G;
typedef struct { s16 x; s16 y; s32 p4; s32 p8; void (*cb)(s32); } C;
typedef struct { u8 pad[0x1c]; } T1;

extern G data_ov004_0213e0c8;
extern s8 data_021318a6;

extern u8 *func_020e89a0(void);
extern void func_ov004_02136d70(C *);
extern void func_ov004_021335fc(void);
extern s32 func_ov004_0213364c(void);
extern u8 *func_02083330(void);
extern u8 *func_0201db30(s32, void *, s32, s32);
extern void func_ov004_0213a2c4(void);
extern void func_ov004_02133c7c(C *);
extern void func_ov004_02133d98(s32);
extern void func_ov004_0213cfc4(void);
extern void func_ov004_02139164(void);
extern void func_0201dcf4(void *);
extern s32 func_ov004_0213932c(C *);
extern s32 func_020b1cfc(s32, s32, void *, s32);
extern void func_ov004_02135ca4(void);
extern void func_ov004_02136420(void);
extern void func_ov004_0213a02c(C *);
extern void func_0201dd54(void *);
extern s32 func_ov004_02133bd8(s32, s32, s32);
extern void func_ov004_02133fb8(s32);
extern void func_020e8964(C *, s32);
extern void func_ov004_02139de4(C *);
extern void func_ov004_02139eac(C *);
extern void func_ov004_0213d1d0(void);
extern s32 func_0209179c(s32);
extern void func_ov004_0213ce44(C *);
extern void func_02042534(s32, s32, s32);
extern void func_ov004_0213d01c(void);
extern void func_ov004_0213d064(void);
extern void func_ov004_0213abc8(void);
extern s32 func_020d0f6c(s32, s32, s32);
extern void func_020d0f7c(s32, s32);
extern s32 func_02027de8(s32);
extern void func_0201dcb8(void *);
extern void func_ov004_02134510(s32);
extern void func_ov004_0213acc4(void);
extern void func_ov004_0213ad30(void);
extern u32 func_0201ead8(void);
extern u32 func_0201eac8(void);
extern u32 func_020ca450(void);
extern s32 func_020ca3f8(u8 *, u8 *);
extern s32 func_020ca7b4(void *, s32, s32, s32);
extern void func_020ca4ac(void);
extern void func_ov004_0213d128(u32, u32);
extern void func_ov004_02137a78(void *);
extern void func_ov004_02139b44(s32, void *);
extern void func_ov004_02134064(void);
extern s32 func_ov004_02137c34(void);
extern void func_ov004_0213a5d0(void);
extern void func_ov004_0213a7ac(C *);
extern void func_ov004_0213a964(C *);
extern s32 func_ov004_0213cf50(void);
extern s32 func_ov004_0213cb64(C *, u32);
extern void func_ov004_0213d264(void);
extern s32 func_020e8b6c(void);
extern void func_ov004_0213a468(C *);
extern void func_ov004_02137d90(void);
extern void func_ov004_02139840(C *, s32, s32);
extern void func_ov004_02139790(void *);
extern void func_ov004_0213a1e0(C *);
extern void func_ov004_02138768(void);
extern void func_020b26d8(s32);
extern void func_ov004_021390e0(C *, s32, s32);
extern void func_ov004_0213cda0(void);
extern void func_ov004_0213c4cc(C *);
extern s32 func_020d3a5c(void);
extern s32 func_020ef450(void);
extern void func_020d0c78(s32, s32);
extern void func_020d0c20(s32, s32);
extern void func_ov004_02133668(void);
extern void func_ov004_021377fc(C *);

#define DD (data_ov004_0213e0c8.d)
#define REG (*(volatile u16 *)0x4000304)

void func_ov004_0213d284(C *a)
{
    u8 b1d, b1c;
    s32 s18;
    u8 *h14;
    u16 *p10;
    u8 *h0c;
    s32 s8v;
    u8 *g;
    u32 s0;
    u32 keys, keys2;
    s32 r10;
    s32 i;
    u8 *r4;

    g = func_020e89a0();
    func_ov004_02136d70(a);
    data_021318a6 = DD->sa[DD->k];
    func_ov004_021335fc();
    i = 1;
    goto wa;
wa1:
    a->cb(i);
wa:
    if (func_ov004_0213364c() == 0) goto wa1;
    p10 = &DD->pair[0].a;
    {
        u32 n;
        Pr *dst;
        Pr *src;
        src = (Pr *)(func_02083330() + 0x1ec + 0x2800);
        dst = (Pr *)p10;
        n = 5;
        do {
            *dst = *src;
            src++;
            dst++;
        } while (--n);
    }
    i = 0;
    DD->k = 0;
    goto cs;
bs:
    if (DD->sb[i] == 0) goto fs;
    i++;
cs:
    if (i < 5) goto bs;
fs:
    ((volatile G *)&data_ov004_0213e0c8)->d->k2 = i;
    h14 = func_0201db30(6, func_ov004_0213a2c4, 0x1000, a->x);
    func_ov004_02133c7c(a);
    func_ov004_02133d98(data_021318a6);
    func_ov004_0213cfc4();
    func_ov004_02139164();
top:
    func_0201dcf4(h14);
    if (func_ov004_0213932c(a) != 0) goto end;
    DD->cnt = 0;
    DD->h34 = func_020b1cfc(0, 0x7c, func_ov004_02135ca4, 0);
    if (((FlagA1 *)(g + 0xa1))->bit4 == 0) {
        DD->h38 = func_020b1cfc(0, 0x80, func_ov004_02136420, 0);
    }
    func_ov004_0213a02c(a);
    func_0201dd54(h14);
    {
        s32 hh = func_ov004_02133bd8(0x3e97, 0x17, 0x16);
        DD->stack[DD->sp++] = hh;
    }
    func_ov004_02133fb8(0);
    func_ov004_0213cfc4();
    func_ov004_02139164();
    a->cb(4);
    func_020e8964(a, 0);
    func_ov004_02139de4(a);
    func_ov004_02139eac(a);
    func_ov004_0213d1d0();
    s8v = func_0209179c(0);
    func_ov004_0213ce44(a);
    if (s8v != 0) {
        func_02042534(s8v, 0x3c, 0x32);
        a->cb(0x3c);
    }
    r4 = func_0201db30(6, func_ov004_0213d01c, 0x400, a->x);
    r10 = func_020d0f6c(6, 0, 0);
    func_020d0f7c(r10, 1);
w3:
    if (func_02027de8(r10) == 0) {
        r10 = 0;
    } else {
        a->cb(1);
        goto w3;
    }
    func_0201dcb8(r4);
    a->cb(8);
    func_ov004_02134510(0x801c);
    a->cb(0x20);
    if (s8v != 0) {
        func_02042534(s8v, 0x3c, 0x64);
        a->cb(0x3c);
    }
    func_ov004_0213acc4();
    DD->flag = 1;
    (*p10)++;
    if (*p10 > 999) *p10 = 999;
    h0c = func_0201db30(6, func_ov004_0213abc8, 0x1000, a->x);
    func_ov004_0213ad30();
    s18 = 0;
    a->cb(1);
loop:
    keys = func_0201ead8();
    keys2 = func_0201eac8();
    s0 = func_020ca450();
    if (s0 & 5) {
        if (func_020ca3f8(&b1d, &b1c) != 0) {
            s32 x = func_020ca7b4((u8 *)DD + 0x8dac, b1d, b1c, 4);
            s32 v = 0;
            switch (x) {
            case 2: v = 1; break;
            case 3: v = 2; break;
            case 5: v = 0x100; break;
            case 0: v = 0x400; break;
            case 1: v = 0x800; break;
            case 4:
                if (s0 & 4) {
                    v = 8;
                    func_020ca4ac();
                }
                break;
            }
            if (v != 0) {
                if (s0 & 4) keys |= v;
                else keys2 |= v;
            }
        }
    }
    func_ov004_0213d128(keys, keys2);
    if (DD->cur < DD->lim) {
        s32 t = DD->tab[DD->cur];
        if (t >= 0 && DD->cnt == t) {
            func_ov004_02137a78(p10);
            func_ov004_02139b44(DD->cur, p10);
            func_ov004_02134064();
            func_ov004_02139164();
            DD->n = DD->n + 1;
            DD->d84 = func_020d0f6c(1, 0, 0);
            func_020d0f7c(DD->d84, 1);
            func_ov004_02134510(0x8018);
            func_ov004_0213a5d0();
w4:
            if (func_ov004_02137c34() != 0) {
                a->cb(1);
                goto w4;
            }
            func_ov004_0213a7ac(a);
            func_ov004_0213a964(a);
w5:
            if (func_02027de8(DD->d84) != 0) {
                a->cb(1);
                goto w5;
            }
            DD->d84 = 0;
            if (func_ov004_0213cf50() != 0) {
                s18 = 1;
                goto after;
            }
            if (DD->cur + 1 == DD->lim) goto after;
            DD->cur = DD->cur + 1;
            func_ov004_0213ad30();
        }
    }
    DD->cnt++;
    {
        u8 *tb = (u8 *)DD->tbl;
        s32 lim = *(u16 *)(tb + data_021318a6 * 0x1c + 8);
        if (DD->cnt >= lim) DD->cnt = lim;
    }
    if (DD->cur + 1 != DD->lim) {
        if (func_ov004_0213cb64(a, keys) != 0) {
            func_ov004_0213d264();
            goto after;
        }
    }
    a->cb(1);
    goto loop;
after:
    if (DD->f9f0 == 0) {
        if (s18 == 0) {
            u8 *e = DD->tbl + data_021318a6 * 0x1c;
            s32 lim;
            for (;;) {
                DD->cnt++;
                lim = *(u16 *)(e + 8);
                if (DD->cnt >= lim) break;
                a->cb(1);
            }
            DD->cnt = lim;
        }
        i = 0;
        goto c6;
b6:
        *(u16 *)((u8 *)DD + i * 0xc + 0xa12) = 0;
        i++;
c6:
        if (i < func_020e8b6c()) goto b6;
        a->cb(0x1e);
        i = 0;
        goto c7;
b7:
        if (DD->ents[i].a != 0) DD->ents[i].b = 1;
        i++;
c7:
        if (i < 0x20) goto b7;
        func_ov004_0213a468(a);
        if (s8v != 0) {
            func_02042534(s8v, 0x3c, 0x32);
            a->cb(0x3c);
        }
        func_ov004_0213d264();
        func_ov004_02134510(0x801d);
        a->cb(0x18);
        r4 = func_0201db30(6, func_ov004_0213d064, 0x400, a->x);
        r10 = func_020d0f6c(7, 0, 0);
        func_020d0f7c(r10, 1);
w8:
        if (func_02027de8(r10) == 0) {
            r10 = 0;
        } else {
            a->cb(1);
            goto w8;
        }
        func_0201dcb8(r4);
        if (s8v != 0) {
            func_02042534(s8v, 0x3c, 0x64);
            a->cb(0x3c);
        }
        func_ov004_02137d90();
        func_ov004_02139840(a, 0, s18);
        func_ov004_02139790(p10);
        func_020e8964(a, 1);
        REG &= ~0x8000;
    }
    func_ov004_0213a1e0(a);
    func_ov004_02138768();
    func_020b26d8(DD->h34);
    if (DD->h38 != 0) {
        func_020b26d8(DD->h38);
        DD->h38 = 0;
    }
    if (r10 != 0) {
w9:
        if (func_02027de8(r10) != 0) {
            a->cb(1);
            goto w9;
        }
    }
    a->cb(1);
    if (DD->f9f0 != 0) {
        func_ov004_021390e0(a, 0xabe7, DD->cur);
        DD->f9f0 = 0;
        func_ov004_0213cda0();
    }
    i = 0;
    goto c10;
b10:
    if (DD->ents[i].a != 0) DD->ents[i].b = 1;
    i++;
c10:
    if (i < 0x20) goto b10;
    func_ov004_0213a468(a);
    func_0201dcb8(h0c);
    DD->flag = 0;
    DD->k = DD->k + 1;
    if (DD->sa[DD->k] != 0) goto top;
end:
    REG &= ~0x8000;
    func_ov004_0213d264();
    func_0201dcb8(h14);
    func_ov004_0213c4cc(a);
    if (func_020d3a5c() == 0x172) {
        func_020d0c78(0xc3, func_020ef450());
    }
    func_020d0c20(0x3a, 1);
    func_020d0c20(0x711, 1);
    func_020d0c20(0x4a, 1);
    func_ov004_02133668();
    func_ov004_021377fc(a);
}
