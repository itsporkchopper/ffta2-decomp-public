#include "types.h"
typedef struct Obj Obj;
typedef struct { Obj *head; u16 n; } List;
typedef struct { u32 f0; List *list; Obj *cur; } G;
extern G data_021299e8;

struct Obj { s32 pad0; Obj *next; s32 id; };
Obj *func_02053150(s32 id)
{
    Obj *o = data_021299e8.list->head;
    goto cond;
body:
    if (id == o->id) return o;
    o = o->next;
cond:
    if (o != 0) goto body;
    return 0;
}
