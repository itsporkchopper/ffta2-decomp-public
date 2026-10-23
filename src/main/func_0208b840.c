#include "types.h"
typedef struct {
    s16 x0, h2, h4;
    u8 p6[0x2d];
    u8 b33;
    u8 b34;
    u8 b35;
    u8 b36;
    u8 b37;
    u16 f38 : 1;
    u16 f38r : 15;
    u16 h3a;
} E;
typedef struct { u8 p0[8]; u16 n; u8 p[2]; E e[1]; } F0;
typedef struct { u8 p0[8]; u8 cnt; u8 p9[3]; u32 off[1]; } F1;
typedef struct { u8 p0[6]; u16 n6; u8 sz; u8 p9[7]; u16 off; } F2;
typedef struct {
    u8 p0[0x16];
    u16 h16;
    u8 b18;
    u8 p19;
    u16 h1a[8];
    u16 h2a;
    u8 b2c;
    u8 p2d;
    u16 h2e[8];
    u8 p3e[0x92];
    F0 *fd0;
    u8 pd4[0xc];
    u8 *fe0;
} S;
extern void func_02009594(void *, s32, s32);
extern void func_02009650(void *, void *, s32);
extern void *func_0201f134(s32, s32, s32, s32);
extern void func_0201f188(void *);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void func_0208b840(S *s)
{
    u32 a;
    u32 b;
    u32 t;
    u16 *hp;
    E *e1;
    u32 n;
    E *buf;
    u32 k;
    u32 j;
    u8 ub[8];
    u8 ua[8];
    u16 *arr;
    u32 off;
    u32 i;
    F2 *f2;
    u16 *p;
    s32 cnt;
    u16 *pp;
    s32 sz;
    s32 sz2;
    s32 q;
    n = s->fd0->n;
    sz2 = n * 0x3c;
    sz = sz2 + n * 2;
    buf = func_0201f134(5, sz >= 0 ? sz : -sz, 5, 0);
    func_02009594(buf, 0, sz);
    arr = (u16 *)((u8 *)buf + sz2);
    func_02009650(s->fd0->e, buf, sz2);
    s->h16 = 0;
    i = 0;
    goto cA;
bA:
    if (buf[i].f38 == 0) {
        arr[s->h16] = i;
        s->h16++;
    }
    i++;
cA:
    if (i < n) goto bA;
    s->h2a = 0;
    if (s->h16 < n) {
        i = 0;
        goto cB;
bB:
        if (buf[i].f38 != 0) {
            arr[s->h16 + s->h2a] = i;
            s->h2a++;
        }
        i++;
cB:
        if (i < n) goto bB;
    }
    i = s->h16 - 1;
    goto cC;
oC:
    k = 0;
    goto cC2;
bC:
    t = k;
    a = arr[t];
    pp = &arr[t];
    b = pp[1];
    k++;
    if (buf[a].b37 > buf[b].b37) {
        pp[1] = a;
        arr[t] = b;
    }
cC2:
    if ((s32)k < (s32)i) goto bC;
    i--;
cC:
    if ((s32)i >= 0) goto oC;
    i = 0;
    goto cD;
bD:
    e1 = &s->fd0->e[i];
    func_02009650(&buf[arr[i]], e1, 0x3c);
    i++;
cD:
    if ((s32)i < s->h16) goto bD;
    i = s->h2a - 1;
    goto cE;
oE:
    k = 0;
    goto cE2;
bE:
    t = s->h16 + k;
    a = arr[t];
    pp = &arr[t];
    b = pp[1];
    k++;
    if (buf[a].b33 > buf[b].b33) {
        pp[1] = a;
        arr[t] = b;
    }
cE2:
    if ((s32)k < (s32)i) goto bE;
    i--;
cE:
    if ((s32)i >= 0) goto oE;
    i = s->h16;
    goto cF;
bF:
    e1 = &s->fd0->e[i];
    func_02009650(&buf[arr[i]], e1, 0x3c);
    i++;
cF:
    if (i < n) goto bF;
    i = 0;
    goto cG;
bG:
    off = i * 0x3c;
    j = 0;
    goto cG2;
bG2:
    if (ub[j] == ((u8 *)s->fd0)[off + 0x43]) goto dG;
    j++;
cG2:
    cnt = s->b18;
    if ((s32)j < cnt) goto bG2;
dG:
    if (j == cnt) {
        s->h1a[j] = 1;
        ub[j] = s->fd0->e[i].b37;
        s->b18++;
    } else {
        hp = s->h1a;
        hp[j] = hp[j] + 1;
    }
    i++;
cG:
    if ((s32)i < s->h16) goto bG;
    goto cH;
bH:
    off = i * 0x3c;
    j = 0;
    goto cH2;
bH2:
    if (ua[j] == ((u8 *)s->fd0)[off + 0x3f]) goto dH;
    j++;
cH2:
    cnt = s->b2c;
    if ((s32)j < cnt) goto bH2;
dH:
    if (j == cnt) {
        s->h2e[j] = 1;
        ua[j] = s->fd0->e[i].b33;
        s->b2c++;
    } else {
        hp = s->h2e;
        hp[j] = hp[j] + 1;
    }
    i++;
cH:
    if (i < n) goto bH;
    if (s->fe0 != 0) {
        i = 0;
        goto cI;
bI:
        f2 = (F2 *)(s->fe0 + ((F1 *)s->fe0)->off[i]);
        p = (u16 *)((u8 *)f2 + f2->off);
        q = 0;
        goto cI2;
bI2:
        j = 0;
        goto cI3;
bI3:
        if (*p == arr[j]) {
            *p = j;
            goto dI;
        }
        j++;
cI3:
        if (j < n) goto bI3;
dI:
        p = (u16 *)((u8 *)p + f2->sz);
        q++;
cI2:
        if (q < f2->n6) goto bI2;
        i++;
cI:
        if ((s32)i < ((F1 *)s->fe0)->cnt) goto bI;
    }
    if (buf != 0) func_0201f188(buf);
    {
        E *e = s->fd0->e;
        i = 0;
        goto cJ;
bJ:
        switch (e->b35) {
        case 0: e->h3a = e->h4 + 0x68; break;
        case 1: e->h3a = e->h4 + 0x48; break;
        case 2: e->h3a = 0x890; break;
        case 3: e->h3a = 0x20; break;
        }
        i++;
        e++;
cJ:
        if (i < n) goto bJ;
    }
}
