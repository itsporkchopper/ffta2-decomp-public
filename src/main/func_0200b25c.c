#include "types.h"
typedef struct P P;
typedef struct { u32 f0; u16 h4; u16 h6; u32 w8; u32 fc; u32 f10; u8 name[1]; } D;
typedef struct { P *p; u32 pos; } X;
typedef struct { u8 pad0[8]; P *p; u8 pad[0x1a]; u16 h26; u32 w28; u32 w2c; D *d30; u32 w34; } F;
typedef struct { u8 b; u8 pad; u16 h; } Bf;
extern s32 FSi_ReadTable(X *, void *, u32);
s32 func_0200b25c(F *f) {
    D *d = f->d30;
    X x;
    Bf bf;
    s32 r;
    s32 c;
    x.p = f->p;
    x.pos = f->w28;
    r = FSi_ReadTable(&x, &bf, 1);
    if (r != 0) return r;
    c = bf.b;
    d->f10 = c & 0x7f;
    d->fc = (c >> 7) & 1;
    if (d->f10 == 0) return 1;
    if (f->w34 == 0) {
        r = FSi_ReadTable(&x, d->name, d->f10);
        if (r != 0) return r;
        d->name[d->f10] = 0;
    } else {
        x.pos += d->f10;
    }
    if (d->fc != 0) {
        r = FSi_ReadTable(&x, &bf.h, 2);
        if (r != 0) return r;
        d->f0 = (u32)f->p;
        d->h4 = bf.h & 0xfff;
        d->h6 = 0;
        d->w8 = 0;
    } else {
        d->f0 = (u32)f->p;
        *(u32 *)&d->h4 = f->h26;
        f->h26++;
    }
    f->w28 = x.pos;
    return r;
}
