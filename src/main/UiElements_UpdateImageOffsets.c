#include "types.h"

typedef struct {
    void *p0;
    void *p4;
    u32 lo : 19;
    u32 t : 3;
    u32 f22 : 1;
    u32 hi : 9;
    u8 padc[2];
    u16 h0c;
} ElHdr;

typedef struct {
    u8 pad0[8];
    u32 lo : 19;
    u32 t : 3;
    u32 f22 : 1;
    u32 hi : 9;
    u16 h0c;
    u8 pade[0x13];
    u8 b21;
    s8 s22;
    s8 s23;
} El;

typedef struct {
    u32 f0;
    El **arr;
    s32 n;
} O;

typedef struct { s8 a[3]; } S3;

extern const u8 data_0211a98c[];
extern const s16 data_02114774[];
extern s32 func_020afaa0(El *e);

#pragma opt_strength_reduction off

void UiElements_UpdateImageOffsets(O *o)
{
    S3 tab;
    El *e;
    s32 i;
    s32 v;
    s32 ang;
    s32 lim;
    s32 d;

    tab = *(const S3 *)(data_0211a98c + 9);
    i = o->n - 1;
    goto cond;
body:
    e = o->arr[i];
    if (e->f22 == 0) goto next;
    if (e->t != 2) goto next;
    v = (u8)(e->b21 & 7);
    if (v == 0) goto next;
    if (v & 4) goto next;
    lim = tab.a[e->s23];
    switch (e->s23) {
    case 0:
        ang = (u16)((e->s22 << 14) / lim);
        break;
    case 1:
        ang = (u16)(((lim - e->s22) << 14) / lim);
        break;
    case 2:
        ang = 0;
        break;
    }
    d = (data_02114774[(ang >> 4) * 2] * 4) / 4096;
    if (v == 1) {
        d = -d;
    }
    e->h0c = d + func_020afaa0(e);
    e->s22 = e->s22 + 1;
    if (e->s22 >= lim) {
        e->s22 = 0;
        e->s23 = e->s23 + 1;
        if (e->s23 == 3) {
            e->s23 = 0;
        }
    }
next:
    i--;
cond:
    if (i >= 0) goto body;
}
