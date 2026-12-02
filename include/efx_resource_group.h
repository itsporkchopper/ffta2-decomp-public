#ifndef EFX_RESOURCE_GROUP_H
#define EFX_RESOURCE_GROUP_H

#include "efx_transform_attachment.h"
#include "efx_sequence_resource.h"
#include "efx_node.h"
#include "efx_resource_node.h"

typedef struct EfxResourceGroup {
    u8 typeIndex;
    u8 pad1;
    u8 pad2Bits0To1 : 2;
    u8 borrowsNodeAndElementBlocks : 1;
    u8 borrowTexturePayloadData : 1;
    u8 firstDescriptorLastSelector : 4;
    u8 usesBoundResourceBlocks : 1;
    u8 pad3Bits1To7 : 7;
    u16 resourceId;
    u16 pad6;
    struct EfxResourceGroup *next;
    struct EfxResourceGroup *prev;
    EfxResourceNodeList resourceNodeList;
    EfxSequenceResourceTable sequenceTable;
    EfxTransformResourceTableView transformResources;
    EfxNodeResourceTableView nodeResources;
    EfxElementResourceTableView elementResources;
    u8 pad22c[0x10];
    u8 *packedNodeBlock;
    u8 *packedElementBlock;
    u8 *packedTransformBlock;
    u8 *packedSequenceBlock;
} EfxResourceGroup;
SYSTEM_DATA_ASSERT_SIZE(EfxResourceGroup, 0x24c);

extern EfxResourceGroup *gEfxCurrentResourceGroup;

EfxResourceGroup *Efx_FindResourceGroup(EfxResourceGroup *groupKey);
EfxResourceGroup *Efx_CreateResourceGroup(EfxResourceGroup *prototype);
void Efx_ReleaseResourceGroup(EfxResourceGroup *group);

#endif
