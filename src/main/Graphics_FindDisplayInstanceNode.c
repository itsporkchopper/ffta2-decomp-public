#include "types.h"
extern u32 Graphics_FindDisplayTreeNode(u32 n, u32 id);
u32 Graphics_FindDisplayInstanceNode(u32 *displayInstance, u32 nodeId)
{
    return Graphics_FindDisplayTreeNode(displayInstance[2], nodeId);
}
