#include "types.h"
typedef struct Obj Obj;
typedef struct { Obj *head; u16 n; } List;
typedef struct { u32 f0; List *list; Obj *cur; } G;
extern G gObjManager;
extern Obj *Obj_FindById(s32 id);

extern void Obj_SetTextVisibility(Obj *o, s32 a);
void Obj_SetTextVisibilityById(s32 id, s32 a)
{
    Obj *o = Obj_FindById(id);
    if (o == 0) return;
    Obj_SetTextVisibility(o, a);
}
