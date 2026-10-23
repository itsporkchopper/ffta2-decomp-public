#include "types.h"
typedef struct Obj Obj;
typedef struct { Obj *head; u16 n; } List;
typedef struct { u32 f0; List *list; Obj *cur; } G;
extern G data_021299e8;
extern Obj *func_02053150(s32 id);

extern void func_02053980(Obj *o, s32 a);
void func_020539bc(s32 id, s32 a)
{
    Obj *o = func_02053150(id);
    if (o == 0) return;
    func_02053980(o, a);
}
