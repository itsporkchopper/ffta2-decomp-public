#include "types.h"

extern s32 Map_IsViewMoving(void);

BOOL EventScript_IsMapViewMoveDone(void)
{
    return Map_IsViewMoving() == 0;
}
