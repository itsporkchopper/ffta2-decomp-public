#include "types.h"
typedef struct Obj Obj;
typedef struct { Obj *head; u16 n; } List;
typedef struct { u32 f0; List *list; Obj *cur; } G;
extern G gObjManager;
extern Obj *Obj_FindById(s32 id);

struct Obj { u8 pad0[0x10]; u16 a, b, c, d; };
typedef struct { u16 a, b, c, d; } R;
typedef struct { u16 a, b; } Pt;
void Obj_GetRectById(s32 id, R *out)
{
    Obj *o = Obj_FindById(id);
    if (o == 0 || out == 0) return;
    *(Pt *)out = *(Pt *)&o->a;
    ((Pt *)out)[1] = *(Pt *)&o->c;
}
