#include "types.h"
typedef struct { u32 f0, f4, f8; void (*fc)(u32); } DD;
typedef struct { u32 h, q, x, y; u16 s10, s12; u8 b14, b15; u8 pad16[2]; u8 f18[12]; u8 f24[12]; } E;
typedef struct { u32 f0; } L;
extern void func_02009594(void *, u32, u32);
extern u32 *func_020bca88(void);
extern u32 func_020b4e18(u32, u32);
extern u32 func_020b5424(u32, u32);
extern u32 func_020fae00(u32, u32, u32);
extern u32 func_020fae50(u32, u32, u32);
extern s32 func_020faf54(u32);
extern void func_020e7098(void);
extern u8 *func_020672ec(void);
extern void func_020700dc(void *);
extern s32 func_020701f8(void *);
extern u32 func_020634ec(u32);
extern u32 func_02062464(u32);
extern u32 func_020fad98(u32);
extern u32 func_02070478(void *, s32, u32, const void *, ...);
extern void func_02009650(void *, void *, u32);
extern u32 func_020623ec(u32);
extern void func_020fb060(E *, u32, u32, DD *);
extern void *func_020face4(u32, u32);
extern void func_020ba308(void *);
extern void func_020faa60(u32);
extern s32 func_020b5980(u32, u32);
extern s32 func_020621f8(u32);
extern s32 func_02063524(u32);
extern void func_02070174(void *);
extern void func_0206eb8c(u32);
extern void func_02049b38(u32, s32, DD *);
extern void func_02082154(u8 *, u32, DD *);
extern s32 func_020fb1b0(E *, s32, s32, DD *, u32 *);
extern u32 func_020b82c8(u32, u32);
extern void func_0206c800(u32, u32, u32, u32);
extern void func_020826a0(u8 *, u32);
extern void func_0207270c(u32);
extern void func_02063574(u32);
extern void func_02049724(u32, DD *);
extern u32 func_020415ec(u32, u32);
extern void func_0201f188(u32);
extern void func_02082388(u8 *, DD *, s32, s32, s32);
extern void func_0203a94c(u32, const void *, ...);
extern void func_0203a9c4(u32, u32, u32);
extern void func_020642b0(u8 *, u32, u32);
extern s32 func_020643e8(u8 *);
extern void func_020e70fc(void);
extern void func_020e70ac(void);
extern void *data_0211e610;
extern void *data_0211e618;
extern void *data_0211e624;
static inline s32 z6(u32 p) { return func_020b4e18(p, 6) == 0; }
static inline s32 f20(u32 p) { return (func_020b4e18(p, 8) & 0x20) != 0; }
#define G(o) (*(u32 *)(func_020672ec() + 0xc000 + (o)))
#define SYS (func_020672ec() + 0x6c + 0xc400)
#define SYS2 (func_020672ec() + 0x1b8 + 0x9c00)
#pragma opt_lifetimes off
#pragma opt_common_subs off
s32 func_020fb4c4(u32 A, u32 B, u32 C, u32 D, DD *d)
{
    E w[8];
    u32 arr[12];
    u32 head;
    u32 y;
    u32 nxt;
    s32 f3c;
    s32 f38;
    u32 q;
    s32 f34;
    s32 f30;
    s32 j;
    u32 u1;
    u32 u2;
    s32 n;
    s32 cnt;
    u32 h;
    s32 i;
    s32 fl;
    u32 x;
    u32 off;
    func_02009594(&head, 0, 4);
    func_02009594(w, 0, 0x180);
    f34 = 0;
    f3c = 0;
    cnt = 0;
    if (B != 0) {
        arr[0] = B;
        n = 1;
        goto afterfill;
    }
    n = 0;
    i = 0;
    goto fc;
fb:
    if (func_020bca88()[i] == 0) goto fnx;
    if (z6(func_020bca88()[i]) != 0) goto fnx;
    if (f20(func_020bca88()[i]) != 0) goto fnx;
    arr[n] = func_020bca88()[i];
    n++;
fnx:
    i++;
fc:
    if (i < 12) goto fb;
afterfill:
    f38 = 0;
    j = 0;
    goto jc;
jb:
    h = arr[j];
    if (B != 0) {
        u1 = C;
        u2 = D;
    } else {
        u1 = func_020b5424(h, 0x2e) & 0xff;
        u2 = func_020b5424(h, 0x2f) & 0xff;
    }
    q = func_020fae00(A, u1, u2);
    goto qc;
qb:
    nxt = func_020fae50(q, u1, u2);
    if (func_020faf54(h) == 0) goto qn;
    if (f3c == 0) {
        func_020e7098();
        if (f34 == 0) {
            func_020700dc(SYS);
            do {
                d->fc(1);
            } while (func_020701f8(SYS) == 0);
            f34 = 1;
        }
        f3c = 1;
    }
    f38 = f38 | func_020634ec(h);
    off = cnt * 0x30;
    *(u8 *)((u8 *)w + off + 0x14) = f38;
    *(u16 *)((u8 *)w + off + 0x10) = func_02062464(h);
    x = func_02070478(SYS, 4, 0x4001, &data_0211e610, h, func_020fad98(q), 0);
    y = func_02070478(SYS, 0, 0x4001, &data_0211e618, h, func_020fad98(q), x, 0);
    func_02009650(func_020672ec() + 0x4c0 + 0xc000, (void *)((u8 *)w + off + 0x18), 0xc);
    func_02009650(func_020672ec() + 0xb4 + 0xc400, (void *)((u8 *)w + off + 0x24), 0xc);
    *(u16 *)((u8 *)w + (off + 0x12)) = func_020623ec(h);
    *(u32 *)((u8 *)w + off) = h;
    *(u32 *)((u8 *)w + off + 4) = q;
    *(u32 *)((u8 *)w + off + 8) = x;
    *(u32 *)((u8 *)w + off + 12) = y;
    cnt++;
qn:
    q = nxt;
qc:
    if (q != 0) goto qb;
    j++;
jc:
    if (j < n) goto jb;
    if (f3c == 0) return 0;
    if (f3c != 0) {
    if (f34 != 0) {
        func_02070174(SYS);
        f34 = 0;
    }
    func_0206eb8c(h);
    func_02049b38(0x90e3, -1, d);
    }
    if (B != 0 && cnt != 0) func_02082154(func_020672ec(), 0, d);
    fl = 0;
    i = 0;
    goto c3;
b3:
    off = i * 0x30;
    func_020fb060((E *)((u8 *)w + off), u1, u2, d);
    func_020ba308(func_020face4(A, w[i].q));
    func_020faa60(2);
    func_020faa60(1);
    if (func_020b5980(w[i].h, 2) != 0) goto set;
    if (func_020621f8(w[i].h) == 0) goto n3;
set:
    fl = 1;
n3:
    i++;
c3:
    if (i < cnt) goto b3;
    f30 = 0;
    if (fl != 0) {
        if (f34 == 0) {
            func_020700dc(SYS);
            do {
                d->fc(1);
            } while (func_020701f8(SYS) == 0);
            f34 = 1;
        }
        f30 = func_020fb1b0(w, cnt, 1, d, &head);
    }
    if (f38 != 0) goto l9a4;
    if (func_02063524(B) == 0) goto lad0;
l9a4:
    if (f34 == 0) {
        func_020700dc(SYS);
        do {
            d->fc(1);
        } while (func_020701f8(SYS) == 0);
    }
    i = 0;
    goto c4;
b4:
    off = i * 0x30;
    if (func_020621f8(w[i].h) == 0) goto n4;
    if (w[i].b14 != 0) goto do4;
    if (func_02063524(w[i].h) == 0) goto n4;
do4:
    func_0206c800(w[i].h, 0x3b, (u16)func_020b82c8(0x3b, 3), 3);
    func_020826a0(func_020672ec(), G(0x91c));
    func_0207270c(G(0x91c));
    G(0x91c) = 0;
    if (w[i].b14 == 0) func_02063574(w[i].h);
n4:
    i++;
c4:
    if (i < cnt) goto b4;
    func_02070174(SYS);
    func_0206eb8c(h);
    f34 = 0;
lad0:
    if (head != 0) {
        func_02049724(head, d);
        while (head != 0) {
            q = head;
            head = func_020415ec(q, q);
            func_0201f188(q);
        }
    }
    if (f34 != 0) func_02070174(SYS);
    if (B != 0 && cnt != 0) {
        func_02082388(func_020672ec(), d, f30, f30, 0);
        func_0203a94c(G(0x910), &data_0211e624);
        func_0203a9c4(G(0x910), 3, 1);
        if (f30 != 0) {
            func_02082154(func_020672ec(), 0, d);
            func_020fb1b0(w, cnt, 0, d, &head);
            func_02082388(func_020672ec(), d, 0, 0, 1);
        }
        if (head != 0) {
            func_02049724(head, d);
            while (head != 0) {
                q = head;
                head = func_020415ec(q, q);
                func_0201f188(q);
            }
        }
        i = 0;
        goto c5;
b5:
        func_020642b0(SYS2, w[i].h, 0);
        i++;
c5:
        if (i < cnt) goto b5;
w5:
        d->fc(1);
        if (func_020672ec() == 0) fl = 1;
        else fl = func_020643e8(SYS2);
        if (fl == 0) goto w5;
        func_020e70fc();
        func_020e70ac();
    }
    return f3c;
}
