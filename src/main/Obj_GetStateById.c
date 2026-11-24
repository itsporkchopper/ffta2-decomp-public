#include "types.h"
typedef struct Obj Obj;
typedef struct { Obj *head; u16 n; } List;
typedef struct { u32 f0; List *list; Obj *cur; } G;
extern G data_021299e8;
extern Obj *Obj_FindById(s32 id);

struct Obj { u8 pad[0x1a4]; s32 st; };
s32 Obj_GetStateById(s32 id)
{
    Obj *o = Obj_FindById(id);
    if (o != 0) return o->st;
    return 6;
}
