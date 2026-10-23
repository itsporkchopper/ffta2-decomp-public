#include "types.h"
typedef struct Obj Obj;
typedef struct { Obj *head; u16 n; } List;
typedef struct { u32 f0; List *list; Obj *cur; } G;
extern G data_021299e8;
extern Obj *func_02053150(s32 id);

extern void func_0204ea48(Obj *o, s32 a);
extern void func_0204ea60(Obj *o, s32 a);
extern void func_0204ea90(Obj *o);
void func_0205370c(s32 id)
{
    Obj *o = func_02053150(id);
    if (o == 0) return;
    func_0204ea48(o, 1);
    func_0204ea60(o, 1);
    func_0204ea90(o);
}
