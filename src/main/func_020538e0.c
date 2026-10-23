#include "types.h"
typedef struct Obj Obj;
typedef struct { Obj *head; u16 n; } List;
typedef struct { u32 f0; List *list; Obj *cur; } G;
extern G data_021299e8;
extern Obj *func_02053150(s32 id);

struct Obj { u8 pad[0x270]; u32 fl; };
void func_020538e0(s32 id)
{
    Obj *o = func_02053150(id);
    if (o == 0) return;
    if (data_021299e8.cur != 0) data_021299e8.cur->fl &= ~0x10;
    data_021299e8.cur = o;
    o->fl |= 0x10;
}
