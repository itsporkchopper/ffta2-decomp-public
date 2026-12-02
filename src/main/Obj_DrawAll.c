#include "obj_window.h"

extern ObjWindowManager gObjManager;
extern void Obj_DrawMessageWindow(ObjWindow *window);
extern void Obj_DrawFramedWindow(ObjWindow *window);
extern void Obj_DrawListWindow(ObjWindow *listWindow);
void Obj_DrawAll(void)
{
    ObjWindow *object = gObjManager.objectList->head;
    goto cond;
body:
    switch (object->kind) {
    case 0: Obj_DrawMessageWindow(object); break;
    case 1: Obj_DrawFramedWindow(object); break;
    case 2: Obj_DrawListWindow(object); break;
    case 3: break;
    }
    object = object->next;
cond:
    if (object != 0) goto body;
}
