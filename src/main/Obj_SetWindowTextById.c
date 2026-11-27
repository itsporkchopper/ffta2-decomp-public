#include "types.h"
typedef struct Obj Obj;
struct Obj {
    u8 p0[0xc]; s32 type;
    u8 p1[0x290 - 0x10]; s32 f290;
    u8 p2[0x350 - 0x294];
    u32 : 1; u32 b1 : 1; u32 b2 : 1; u32 : 1; u32 b4 : 1;
};
typedef struct { Obj *o; s32 a; s32 f; u32 x : 1; u32 y : 1; u32 z : 1; } S;
extern Obj *Obj_FindById(s32 id);
extern void Obj_SetMessageWindowText(Obj *o, s32 a, s32 f);
extern void Obj_SetFramedWindowText(S *s);
void Obj_SetWindowTextById(s32 id, s32 a)
{
    S s;
    Obj *o = Obj_FindById(id);
    if (o == 0) return;
    switch (o->type) {
    case 0:
        Obj_SetMessageWindowText(o, a, o->f290);
        break;
    case 1:
        s.o = o;
        s.a = a;
        s.f = o->f290;
        s.x = o->b1;
        s.y = o->b2;
        s.z = o->b4;
        Obj_SetFramedWindowText(&s);
        break;
    }
}
