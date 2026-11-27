#include "types.h"
typedef struct Obj Obj;
typedef struct { Obj *head; u16 n; } List;
typedef struct { u32 f0; List *list; Obj *cur; } G;
extern G gObjManager;
extern Obj *Obj_FindById(s32 id);

struct Obj { u8 pad0[0xc]; s32 type; };
extern void Obj_DestroyFramedWindowTextObjects(Obj *o);
void Obj_ClearFramedWindowTextById(s32 id)
{
    Obj *o = Obj_FindById(id);
    if (o == 0) return;
    if (o->type != 1) return;
    Obj_DestroyFramedWindowTextObjects(o);
}
