#include "types.h"
typedef struct { u8 pad[0x364]; u32 f364_0 : 1; } Obj;
extern Obj *func_02053150(s32 id);

void func_0205448c(s32 id, s32 v)
{
    Obj *o = func_02053150(id);
    if (v != 0) o->f364_0 = 1; else o->f364_0 = 0;
}
