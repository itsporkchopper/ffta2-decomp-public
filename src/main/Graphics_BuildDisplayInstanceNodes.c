#include "types.h"
extern u32 Graphics_BuildDisplayInstanceTree(u32 a, u32 b, u32 c, u32 d, u32 e, u32 *f);
void Graphics_BuildDisplayInstanceNodes(u32 *o, u32 x)
{
    u32 t;
    o[2] = (u32)(o + 8);
    Graphics_BuildDisplayInstanceTree(o[2], o[1], o[0], 0, x, &t);
}
