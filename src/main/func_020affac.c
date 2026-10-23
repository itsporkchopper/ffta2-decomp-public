#include "types.h"
typedef struct { u32 id : 8; u32 p1 : 15; u32 b23 : 1; u32 al : 2; } Fl;
typedef struct { s32 f0; s16 f4; s16 f6; s32 f8; u32 fc; u32 f10; u32 f14; u32 f18; u8 f1c; u8 f1d; u16 f1e; u8 f20_0 : 1; u8 f20_rest : 7; u8 pad[3]; } Q;
typedef struct { u8 pad[0x32]; s16 f32; s32 f34; s32 f38; u8 pad2[2]; u8 f3e; u8 f3f; } P;
typedef struct { u32 pad0; u32 pad1; Fl fl; s16 fc; s16 fe; u16 f10; u8 pad[6]; s32 f18; u32 f1c; u32 f20; u16 f24; u8 f26; } O;
extern void func_02009594(void *, u32, u32);
extern s32 func_02085414(u32, u32);
extern s32 func_020aff7c(O *);
extern void func_0204d344(Q *);
#pragma opt_propagation off
void func_020affac(O *o, P *p)
{
    Q q;
    s32 s;
    s32 x;
    s32 y;
    u8 col;
    u16 pc;
    u32 packed;
    u8 r, g, b;
    if (o->f18 == -1 || o->f20 == 0) {
        return;
    }
    s = p->f3f;
    x = o->fc;
    y = (s16)(p->f32 + o->fe);
    func_02009594(&q, 0, 0x24);
    q.f8 = -100;
    q.f18 = 0x1000;
    q.f1c = 0x1f;
    q.f10 = 0;
    q.f1e = 0x7fff;
    switch (o->fl.al) {
    case 1:
        x = (s16)(x + o->f10 - func_02085414(o->f20, o->f1c) - 1);
        break;
    case 2:
        x = (s16)(x + ((o->f10 - func_02085414(o->f20, o->f1c) - 1) >> 1));
        break;
    }
    col = o->fl.b23;
    pc = o->f24;
    r = ((pc & 0x1f) * s) / 31;
    g = (((pc & 0x3e0) >> 5) * s) / 31;
    b = (((pc & 0x7c00) >> 10) * s) / 31;
    packed = r | (g << 5) | (b << 10);
    q.f20_0 = col;
    q.f4 = x;
    q.f6 = y;
    q.f8 = -p->f34;
    q.f18 = 0x1000;
    q.fc = o->f20;
    q.f14 = o->f1c;
    q.f0 = func_020aff7c(o);
    q.f1c = p->f3e;
    q.f10 = o->f26;
    q.f1e = packed;
    if (o->fl.b23) {
        p->f38 += 1;
        p->f34 -= 100;
    }
    func_0204d344(&q);
}
