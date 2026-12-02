#include "efx_resource_group.h"

extern void Mem_FreeAny(void *);

void EfxSequenceResource_ClearTable(void)
{
    s32 i = 0;
    s32 j;
    EfxSequenceResourceDescriptor *descriptor;
    if (gEfxCurrentResourceGroup->usesBoundResourceBlocks) {
        goto c1;
b1:
        descriptor = gEfxCurrentSequenceResourceTable->descriptors[i];
        if (descriptor) {
            j = 0;
            goto c2;
b2:
            {
                EfxCommandResource *commandResource = descriptor->commandResources[j];
                if (commandResource && commandResource->header.transformSetupMode == 0) Mem_FreeAny(commandResource);
            }
            j++;
c2:
            if (j < 0x10) goto b2;
        }
        i++;
c1:
        if (i < 0x80) goto b1;
        if (gEfxCurrentResourceGroup->packedSequenceBlock) {
            Mem_FreeAny(gEfxCurrentResourceGroup->packedSequenceBlock);
            gEfxCurrentResourceGroup->packedSequenceBlock = 0;
        }
    } else {
        goto c3;
b3:
        if (gEfxCurrentSequenceResourceTable->descriptors[i]) EfxSequenceResource_Release(i);
        i++;
c3:
        if (i < 0x80) goto b3;
    }
    EfxSequenceResource_InitTable();
}
