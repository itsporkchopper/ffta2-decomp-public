#include "obj_window.h"
extern ObjWindow *Obj_FindById(s32 objectId);

u32 Obj_GetSelectedItemById(s32 objectId)
{
    ObjListWindow *listWindow = (ObjListWindow *)Obj_FindById(objectId);
    if (listWindow != 0 && listWindow->base.kind == 2) return listWindow->rowItemIds[listWindow->selectedChoice];
    return 0;
}
