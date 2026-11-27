#include "types.h"
typedef struct Obj Obj;
typedef struct { Obj *head; u16 n; } List;
typedef struct { u32 f0; List *list; Obj *cur; } G;
extern G gObjManager;
extern Obj *Obj_FindById(s32 id);

extern void Obj_RequestClose(Obj *o);
void Obj_RequestCloseById(s32 id)
{
    Obj *o = Obj_FindById(id);
    if (o == 0) return;
    Obj_RequestClose(o);
}
