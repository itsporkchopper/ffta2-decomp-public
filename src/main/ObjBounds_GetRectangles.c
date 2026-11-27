#include "types.h"
extern u8 gObjManager;
extern u8 data_021299f4[];
u8 *ObjBounds_GetRectangles(u8 *p)
{
    if (p != 0) *p = gObjManager;
    return data_021299f4;
}
