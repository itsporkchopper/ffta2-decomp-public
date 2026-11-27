#include "types.h"

extern void Obj_ClearCurrent(void *o);
extern void Obj_ClearFramedWindowText(void *o);

void Obj_ReleaseFramedWindowResources(void *o)
{
    Obj_ClearCurrent(o);
    Obj_ClearFramedWindowText(o);
}
