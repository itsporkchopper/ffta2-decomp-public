#include "types.h"
typedef struct Obj Obj;
struct Obj { s32 pad0; Obj *next; s32 id; s32 type; };
typedef struct { Obj *head; u16 n; } List;
typedef struct { u32 f0; List *list; Obj *cur; } G;
extern G gObjManager;
extern void Obj_DrawMessageWindow(Obj *o);
extern void Obj_DrawFramedWindow(Obj *o);
extern void Obj_DrawListWindow(Obj *o);
void Obj_DrawAll(void)
{
    Obj *o = gObjManager.list->head;
    goto cond;
body:
    switch (o->type) {
    case 0: Obj_DrawMessageWindow(o); break;
    case 1: Obj_DrawFramedWindow(o); break;
    case 2: Obj_DrawListWindow(o); break;
    case 3: break;
    }
    o = o->next;
cond:
    if (o != 0) goto body;
}
