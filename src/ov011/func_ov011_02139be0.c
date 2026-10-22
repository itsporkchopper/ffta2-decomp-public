#include "types.h"

typedef struct { s8 bank; } St;
typedef struct { u8 pad[0x218]; St *st; } Obj;

extern s32 func_ov011_02138e8c(Obj *);

BOOL func_ov011_02139be0(Obj *o)
{
    St *st = o->st;
    return st->bank == func_ov011_02138e8c(o);
}
