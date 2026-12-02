#include "types.h"
extern void Obj_ClearCurrent(void *);
extern void Obj_ClearMessageWindowText(void *);
void Obj_ReleaseMessageWindowResources(void *window)
{
    Obj_ClearCurrent(window);
    Obj_ClearMessageWindowText(window);
}
