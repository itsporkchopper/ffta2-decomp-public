#include "types.h"
typedef struct Obj Obj;
typedef struct { Obj *head; u16 n; } List;
typedef struct { u32 f0; List *list; Obj *cur; } G;
extern G gObjManager;
extern Obj *Obj_FindById(s32 id);

struct Obj { u8 pad[0x268]; s32 f268; u32 pad2; u32 fl : 1; };
extern void Obj_RequestClose(Obj *o);
void Obj_RequestCloseAndDestroyByIdPointer(s32 *p)
{
    Obj *o = Obj_FindById(*p);
    if (o == 0) return;
    Obj_RequestClose(o);
    o->fl = 1;
    o->f268 = (s32)p;
}
