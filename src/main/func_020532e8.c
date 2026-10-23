#include "types.h"
typedef struct Obj Obj;
struct Obj { s32 pad0; Obj *next; s32 id; s32 type; };
typedef struct { Obj *head; u16 n; } List;
typedef struct { u32 f0; List *list; Obj *cur; } G;
extern G data_021299e8;
extern void func_0204f944(Obj *o);
extern void func_0204fffc(Obj *o);
extern void func_020525e8(Obj *o);
void func_020532e8(void)
{
    Obj *o = data_021299e8.list->head;
    goto cond;
body:
    switch (o->type) {
    case 0: func_0204f944(o); break;
    case 1: func_0204fffc(o); break;
    case 2: func_020525e8(o); break;
    case 3: break;
    }
    o = o->next;
cond:
    if (o != 0) goto body;
}
