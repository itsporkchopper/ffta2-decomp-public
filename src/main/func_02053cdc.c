#include "types.h"
typedef struct Obj Obj;
typedef struct { Obj *head; u16 n; } List;
typedef struct { u32 f0; List *list; Obj *cur; } G;
extern G data_021299e8;
extern Obj *func_02053150(s32 id);

struct Obj { u8 pad[0x197]; u8 f197; };
void func_02053cdc(s32 id, u32 v)
{
    Obj *o = func_02053150(id);
    if (o == 0) return;
    if (v < 1) v = 1;
    else if (v > 0x1f) v = 0x1f;
    o->f197 = v;
}
