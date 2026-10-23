#include "types.h"
typedef struct Obj Obj;
typedef struct { Obj *head; u16 n; } List;
typedef struct { u32 f0; List *list; Obj *cur; } G;
extern G data_021299e8;
extern Obj *func_02053150(s32 id);

struct Obj { u8 pad0[0xc]; s32 type; };
extern void func_02050630(Obj *o);
void func_020538bc(s32 id)
{
    Obj *o = func_02053150(id);
    if (o == 0) return;
    if (o->type != 1) return;
    func_02050630(o);
}
