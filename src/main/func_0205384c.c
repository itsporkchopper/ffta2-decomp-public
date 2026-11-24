#include "types.h"
typedef struct Obj Obj;
typedef struct { Obj *head; u16 n; } List;
typedef struct { u32 f0; List *list; Obj *cur; } G;
extern G data_021299e8;
extern Obj *Obj_FindById(s32 id);

struct Obj { u8 pad0[0xc]; s32 type; };
extern void func_0204fd9c(Obj *o);
extern void func_020505e4(Obj *o);
void func_0205384c(s32 id)
{
    Obj *o = Obj_FindById(id);
    if (o == 0) return;
    switch (o->type) {
    case 0: func_0204fd9c(o); break;
    case 1: func_020505e4(o); break;
    }
}
