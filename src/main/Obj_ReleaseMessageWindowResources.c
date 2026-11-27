#include "types.h"
extern void Obj_ClearCurrent(void *);
extern void Obj_ClearMessageWindowText(void *);
void Obj_ReleaseMessageWindowResources(void *o)
{
    Obj_ClearCurrent(o);
    Obj_ClearMessageWindowText(o);
}
