#include "types.h"
#pragma opt_lifetimes off

extern s32 func_ov004_021365fc(s32 a);

typedef struct {
    u8 pad0[0x64];
    s32 f64;
    u8 pad1[0x64];
    s32 cc;
    s32 d0[8];
    s32 f0[9];
} S;
typedef struct { u32 a; u32 b; S *p; } GG;
extern GG data_ov004_0213e0c8;

void func_ov004_02136634(s32 idx)
{
    s32 n;
    s32 v;
    s32 i;
    u8 *e = *(u8 **)((u8 *)data_ov004_0213e0c8.p + 0x954) + (u32)idx * 0x1c;
    data_ov004_0213e0c8.p->f64 = *(u16 *)(e + 8);
    data_ov004_0213e0c8.p->d0[0] = func_ov004_021365fc(e[0xa]);
    data_ov004_0213e0c8.p->d0[1] = func_ov004_021365fc(e[0xb]);
    data_ov004_0213e0c8.p->d0[2] = func_ov004_021365fc(e[0xc]);
    data_ov004_0213e0c8.p->d0[3] = func_ov004_021365fc(e[0xd]);
    data_ov004_0213e0c8.p->d0[4] = func_ov004_021365fc(e[0xe]);
    data_ov004_0213e0c8.p->d0[5] = func_ov004_021365fc(e[0xf]);
    data_ov004_0213e0c8.p->d0[6] = func_ov004_021365fc(e[0x10]);
    data_ov004_0213e0c8.p->d0[7] = func_ov004_021365fc(e[0x11]);
    data_ov004_0213e0c8.p->cc = 0;
    i = 0;
    goto c1;
b1:
    if (data_ov004_0213e0c8.p->d0[i] >= 0) data_ov004_0213e0c8.p->cc++;
    i++;
c1:
    if (i < 8) goto b1;
    i = 0;
    goto c2;
b2:
    data_ov004_0213e0c8.p->f0[i] = *(u16 *)(e + 8);
    i++;
c2:
    if (i < 9) goto b2;
    n = 0;
    v = e[0xa]; if (v != 0) data_ov004_0213e0c8.p->f0[n++] = v;
    v = e[0xb]; if (v != 0) data_ov004_0213e0c8.p->f0[n++] = v;
    v = e[0xc]; if (v != 0) data_ov004_0213e0c8.p->f0[n++] = v;
    v = e[0xd]; if (v != 0) data_ov004_0213e0c8.p->f0[n++] = v;
    v = e[0xe]; if (v != 0) data_ov004_0213e0c8.p->f0[n++] = v;
    v = e[0xf]; if (v != 0) data_ov004_0213e0c8.p->f0[n++] = v;
    v = e[0x10]; if (v != 0) data_ov004_0213e0c8.p->f0[n++] = v;
    v = e[0x11]; if (v != 0) data_ov004_0213e0c8.p->f0[n++] = v;
    i = 0;
    goto c3;
b3:
    data_ov004_0213e0c8.p->f0[i] = (*(u16 *)(e + 8) * data_ov004_0213e0c8.p->f0[i]) / 100;
    i++;
c3:
    if (i < n) goto b3;
}
