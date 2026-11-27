#include "types.h"
typedef struct Obj Obj;
struct Obj { s32 pad0; Obj *next; s32 id; s32 type; };
typedef struct { Obj *head; u16 n; } List;
typedef struct { u32 f0; List *list; Obj *cur; } G;
extern G gObjManager;
extern void func_0204f944(Obj *o);
extern void Obj_DrawFramedWindow(Obj *o);
extern void Obj_DrawListWindow(Obj *o);
void func_020532e8(void)
{
    Obj *o = gObjManager.list->head;
    goto cond;
body:
    switch (o->type) {
    case 0: func_0204f944(o); break;
    case 1: Obj_DrawFramedWindow(o); break;
    case 2: Obj_DrawListWindow(o); break;
    case 3: break;
    }
    o = o->next;
cond:
    if (o != 0) goto body;
}
