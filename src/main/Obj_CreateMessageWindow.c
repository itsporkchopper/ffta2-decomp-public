#include "types.h"
typedef struct { u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; u32 b4 : 1; u32 b5 : 1; u32 b6 : 1; u32 b7 : 1; u32 b8 : 1; u32 b9 : 1; u32 b10 : 1; u32 rest : 21; } Bits;
typedef struct { u8 pad[0x8]; s32 id; u8 pad1[0x350 - 0xc]; Bits fl350; u8 pad2[0x384 - 0x354]; s32 f384; } Obj;
typedef struct { u8 pad[0x1c]; s32 f1c; Bits f20; } Par;
typedef struct { Obj *o; u8 *q; s32 f8; Bits fl; } Loc;

extern Obj *Obj_CreateFramedWindow(Par *p, s32 a, s32 b);
extern void Obj_SetFramedWindowText(Loc *l);

s32 Obj_CreateMessageWindow(Par *p, u8 *q)
{
    Obj *o;
    Loc l;
    if (q != 0) o = Obj_CreateFramedWindow(p, q[0], q[1]);
    else o = Obj_CreateFramedWindow(p, 0, 0);
    o->f384 = 0;
    if (q != 0) {
        l.o = o;
        l.q = q;
        l.f8 = p->f1c;
        l.fl.b0 = p->f20.b3;
        l.fl.b1 = p->f20.b4;
        l.fl.b2 = p->f20.b10;
        Obj_SetFramedWindowText(&l);
    }
    o->fl350.b3 = p->f20.b8;
    o->fl350.b4 = p->f20.b10;
    return o->id;
}
