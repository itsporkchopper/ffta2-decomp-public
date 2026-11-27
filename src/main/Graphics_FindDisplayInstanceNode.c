#include "types.h"
extern u32 Graphics_FindDisplayTreeNode(u32 n, u32 id);
u32 Graphics_FindDisplayInstanceNode(u32 *o, u32 id)
{
    return Graphics_FindDisplayTreeNode(o[2], id);
}
