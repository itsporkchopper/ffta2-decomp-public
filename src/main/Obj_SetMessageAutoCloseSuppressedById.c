#include "types.h"
typedef struct { u8 pad[0x364]; u32 f364_0 : 1; } Obj;
extern Obj *Obj_FindById(s32 id);

void Obj_SetMessageAutoCloseSuppressedById(s32 id, s32 v)
{
    Obj *o = Obj_FindById(id);
    if (v != 0) o->f364_0 = 1; else o->f364_0 = 0;
}
