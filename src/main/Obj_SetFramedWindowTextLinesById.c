#include "obj_window.h"
extern ObjWindow *Obj_FindById(s32 objectId);


extern void Obj_SetFramedWindowTextLines(ObjWindow *framedWindow, s32 textLines);
extern void Obj_SetFramedWindowTextVisible(ObjWindow *window, s32 visible);
void Obj_SetFramedWindowTextLinesById(s32 objectId, s32 textLines)
{
    ObjWindow *object = Obj_FindById(objectId);
    if (object == 0) return;
    if (object->kind != 1) return;
    Obj_SetFramedWindowTextLines(object, textLines);
    Obj_SetFramedWindowTextVisible(object, 1);
}
