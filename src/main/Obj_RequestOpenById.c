#include "types.h"
typedef struct Obj Obj;
typedef struct { Obj *head; u16 n; } List;
typedef struct { u32 f0; List *list; Obj *cur; } G;
extern G gObjManager;
extern Obj *Obj_FindById(s32 id);

extern void Obj_SetUpdateEnabled(Obj *o, s32 a);
extern void Obj_SetDrawEnabled(Obj *o, s32 a);
extern void Obj_RequestOpen(Obj *o);
void Obj_RequestOpenById(s32 id)
{
    Obj *o = Obj_FindById(id);
    if (o == 0) return;
    Obj_SetUpdateEnabled(o, 1);
    Obj_SetDrawEnabled(o, 1);
    Obj_RequestOpen(o);
}
