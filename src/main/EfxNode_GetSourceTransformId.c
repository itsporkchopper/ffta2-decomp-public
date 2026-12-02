#include "types.h"

#include "efx_node.h"

u32 EfxNode_GetSourceTransformId(EfxNode *node)
{
    EfxElement *sourceObject = node->sourceElement;
    EfxNodeResource *nodeResource;
    if (sourceObject == 0) return 0;
    nodeResource = (EfxNodeResource *)sourceObject->nodeResource;
    if (nodeResource == 0) return 0;
    switch (nodeResource->transformBindingMode) {
    case 0:
    case 1:
        return 0;
    case 7:
        return sourceObject->transformResourceId;
    default:
        return nodeResource->transformResourceId;
    }
}
