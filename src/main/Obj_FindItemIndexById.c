#include "obj_window.h"
extern ObjWindow *Obj_FindById(s32 objectId);

u32 Obj_FindItemIndexById(s32 objectId, u32 itemId)
{
    ObjListWindow *listWindow = (ObjListWindow *)Obj_FindById(objectId);
    if (listWindow != 0 && listWindow->base.kind == 2) {
        s32 i;
        i = 0;
        goto cond;
body:
        if (itemId == listWindow->rowItemIds[i]) return (u8)i;
        i++;
cond:
        if (i < ((volatile ObjListWindow *)listWindow)->choiceCount) goto body;
    }
    return 0;
}
