#include "types.h"
typedef struct { u8 pad0[0xc]; s32 kind; u8 pad1[0x290 - 0x10]; s32 f290; } Obj;
extern Obj *func_02053150(s32 id);

s32 func_02053fdc(s32 id, s32 v)
{
    Obj *o = func_02053150(id);
    s32 r;
    r = 0;
    if (o != 0) {
        switch (o->kind) {
        case 0:
            r = o->f290;
            o->f290 = v;
            break;
        case 1:
            r = o->f290;
            o->f290 = v;
            break;
        case 2:
            break;
        }
        return r;
    }
    return r;
}
