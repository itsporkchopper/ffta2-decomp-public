#include "efx_node.h"
#include "efx_sequence_resource.h"
#include "efx_sequence_state.h"

extern void EfxTransform_ResetList(void);
extern void Efx_NoopSequenceSelectionHook(void);

void Efx_SelectSequenceResource(s32 sequenceResourceIndex)
{
    EfxNode_ReleaseAll();
    EfxTransform_ResetList();
    gEfxCurrentSequenceSlots->wholeUpdateAccumulator = 0;
    gEfxCurrentSequenceSlots->updateAccumulatorFx12 = 0;
    Efx_ClearSequenceContexts();
    Efx_NoopSequenceSelectionHook();
    {
        EfxSequenceResourceTable *sequenceResourceTable = gEfxCurrentSequenceResourceTable;
        if (sequenceResourceTable->descriptors[sequenceResourceIndex] == 0) {
            if (sequenceResourceIndex == 1) {
                goto c1;
b1:
                if (sequenceResourceTable->descriptors[sequenceResourceIndex] != 0) {
                    Efx_AttachSequenceResource(sequenceResourceIndex);
                    goto out;
                }
                sequenceResourceIndex++;
c1:
                if (sequenceResourceIndex < 0x80) goto b1;
                sequenceResourceTable = 0;
                goto out;
            }
        } else {
            Efx_AttachSequenceResource(sequenceResourceIndex);
        }
    }
out:
    sequenceResourceIndex = 0;
    goto c2;
b2:
    if (gEfxCurrentSequenceSlots->sequences[sequenceResourceIndex] != 0) EfxSequence_Restart(gEfxCurrentSequenceSlots->sequences[sequenceResourceIndex]);
    sequenceResourceIndex++;
c2:
    if (sequenceResourceIndex < 0x10) goto b2;
}
