#include "types.h"
typedef struct Obj Obj;
typedef struct { Obj *head; u16 n; } List;
typedef struct { u32 f0; List *list; Obj *cur; } G;
extern G gObjManager;
extern Obj *Obj_FindById(s32 id);

struct Obj { u8 pad0[0xc]; s32 type; };
extern void Obj_SetFramedWindowTextLines(Obj *o, s32 a);
extern void Obj_SetFramedWindowTextVisible(Obj *o, s32 a);
void Obj_SetFramedWindowTextLinesById(s32 id, s32 a)
{
    Obj *o = Obj_FindById(id);
    if (o == 0) return;
    if (o->type != 1) return;
    Obj_SetFramedWindowTextLines(o, a);
    Obj_SetFramedWindowTextVisible(o, 1);
}
