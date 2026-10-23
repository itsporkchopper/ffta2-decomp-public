#include "types.h"

typedef struct Ent {
    u8 pad0[0x7c];
    s16 f7c;
    s16 f7e;
    s16 f80;
    s16 f82;
    s16 f84;
    s16 f86;
} Ent;

typedef struct Gl {
    u8 pad[0x14];
    u8 *f14;
} Gl;

typedef struct Rec {
    u8 pad0[4];
    s16 f4;
    s16 f6;
    u16 f8;
    u16 fa;
} Rec;

typedef struct A6 {
    u16 h[6];
} A6;

typedef struct Dim {
    s16 pad0[4];
    s16 f8;
} Dim;

typedef struct P {
    Dim *f0;
    u8 pad4[8];
    s16 fc;
    u8 padE[2];
    u16 f10;
    u8 pad12[0xe];
    void *f20;
} P;

typedef struct Obj {
    u8 pad0[0x1c];
    s16 f1c;
    s16 f1e;
    u8 pad20[0x5c];
    u8 f7c;
    u8 pad7d[4];
    u8 f81;
    u16 f82;
    u16 f84;
    s8 f86;
    u8 pad87;
    s32 pad88 : 19;
    s32 f88_19 : 1;
} Obj;

extern Gl data_02131644;
extern void *data_0212f280;
extern const u16 data_0211b078[];

extern Rec *func_020a3ad8(void *g, u32 n);
extern void func_02009594(void *p, s32 v, s32 n);
extern s32 func_020850f8(s32 a, s32 b, s32 c);
extern void func_0204abc8(void *p, s32 a);
extern void func_0204acf4(void *p, void *q, s32 a);
extern s32 func_02085414(void *p, s32 a);

void func_020de63c(Obj *o, s32 a1, P *p)
{
    Rec *rec;
    s32 j;
    s32 d;
    s32 m;
    u8 buf[0x3e];
    A6 arr;
    s32 w;
    s32 t;

    rec = func_020a3ad8(data_0212f280, o->f84);
    if (o == 0) return;
    if (o->f88_19 == 0) {
        t = rec->f4;
        o->f1c = t;
        o->f1c = t + *(s16 *)(data_02131644.f14 + o->f86 * 4 + 0x7c);
        o->f1e = rec->f6 - rec->fa * a1;
        o->f1e = o->f1e + *(s16 *)(data_02131644.f14 + o->f86 * 4 + 0x7e);
    } else {
        t = rec->f4;
        o->f1c = t;
        o->f1c = t + ((Ent *)data_02131644.f14)->f84;
        t = rec->f6;
        o->f1e = t;
        o->f1e = t + ((Ent *)data_02131644.f14)->f86;
    }
    if (o->f88_19 == 0 && p->f20 != 0) {
        m = 0;
        if (o->f82 == 0x4274) {
            arr = *(A6 *)(data_0211b078 + 0x16);
            j = 0;
            goto cond;
        body:
            {
                func_02009594(buf, 0, 0x3e);
                func_0204abc8(buf, func_020850f8(0x4274, 0, 0));
                func_0204acf4(buf, buf, func_020850f8(arr.h[j], 0, 0));
                w = func_02085414(buf, 0);
                if (m < w) m = w;
                j++;
            }
        cond:
            if (j < 6) goto body;
        } else {
            m = func_02085414(p->f20, m);
        }
        if (m < 0x54) m = 0x54;
        d = p->f10 - 0xc - m;
        if (d < 0) d = 0;
        if (o->f86 == 0) {
            o->f1c = o->f1c + d;
        } else {
            o->f1c = o->f1c - d;
            t = p->f0->f8;
            w = t - rec->f4;
            if (w < 0) w = -w;
            p->fc = d + w;
        }
    }
    o->f81 = a1;
}
