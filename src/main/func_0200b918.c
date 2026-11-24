#include "types.h"
typedef struct { u8 pad[0x2c]; u32 f2c; u32 f30; } P;
typedef struct { P *p; u32 pos; } X;
typedef struct { u32 w0; u32 w4; } B;
typedef struct { u8 pad0[8]; P *p; u8 pad[0x24]; u32 w30; u32 w34; u32 w38; } F;
extern s32 func_0200b078(X *, void *, u32);
extern s32 FSi_TranslateCommand(F *, u32);
s32 func_0200b918(F *f) {
    B b;
    X x;
    P *p = f->p;
    u32 t = f->w34;
    s32 r;
    u32 off = t << 3;
    if (off >= p->f30) return 1;
    {
        x.p = p;
        x.pos = p->f2c + off;
        r = func_0200b078(&x, &b, 8);
        if (r != 0) return r;
        f->w30 = b.w0;
        f->w34 = b.w4;
        f->w38 = t;
        return FSi_TranslateCommand(f, 7);
    }
    return 1;
}
