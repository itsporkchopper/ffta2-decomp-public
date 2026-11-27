#include "types.h"
typedef struct Obj Obj;
typedef struct { Obj *head; u16 n; } List;
typedef struct { u32 f0; List *list; Obj *cur; } G;
extern G gObjManager;
extern Obj *Obj_FindById(s32 id);

struct Obj { u8 pad0[0xc]; s32 type; u8 pad[0x31a - 0x10]; u8 f31a; u8 p2[0x68d - 0x31b]; u8 f68d; u8 f68e; u8 f68f; };
u32 Obj_GetChoiceDisplayRowById(s32 id, s32 v)
{
    Obj *o = Obj_FindById(id);
    if (o != 0) {
        switch (o->type) {
        case 0: return o->f31a;
        case 1: return o->f31a;
        case 2: {
            s32 a = o->f68e;
            s32 b = o->f68f;
            s32 c = o->f68d;
            s32 t = b + (v - a);
            if (t < 0) t = 0;
            else if (t >= c) t = c - 1;
            return (u8)t;
        }
        }
    }
    return 0;
}
