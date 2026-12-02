#include "obj_window.h"


extern void Obj_SetMessageWindowTextVisible(ObjWindow *window, s32 visible);
extern void Obj_SetFramedWindowTextVisible(ObjWindow *window, s32 visible);
extern void Obj_SetListWindowTextVisible(ObjWindow *listWindow, s32 visibilityBitValue);
void Obj_SetTextVisibility(ObjWindow *window, s32 visible)
{
    switch (window->kind) {
    case 0: Obj_SetMessageWindowTextVisible(window, visible); break;
    case 1: Obj_SetFramedWindowTextVisible(window, visible); break;
    case 2: Obj_SetListWindowTextVisible(window, visible); break;
    case 3: break;
    }
}
