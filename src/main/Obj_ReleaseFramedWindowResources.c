#include "types.h"

extern void Obj_ClearCurrent(void *object);
extern void Obj_ClearFramedWindowText(void *window);

void Obj_ReleaseFramedWindowResources(void *window)
{
    Obj_ClearCurrent(window);
    Obj_ClearFramedWindowText(window);
}
