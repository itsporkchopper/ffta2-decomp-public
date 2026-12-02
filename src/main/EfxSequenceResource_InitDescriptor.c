#include "efx_sequence_resource.h"

void EfxSequenceResource_InitDescriptor(EfxSequenceResourceDescriptor *descriptor)
{
    EfxSequenceResourceHeader *header = &descriptor->header;
    s32 i;
    header->initialCommandTriggerTick = 0;
    header->timedCommandTriggerTicks[0] = 0;
    header->timedCommandTriggerTicks[1] = 0;
    header->timedCommandTriggerTicks[2] = 0;
    header->timedCommandTriggerTicks[3] = 0;
    header->timedCommandTriggerTicks[4] = 0;
    header->timedCommandTriggerTicks[5] = 0;
    header->firstAttachmentTriggerTick = 0;
    header->attachmentIntervalEndTick = 0;
    header->pad28 = 0;
    header->resourceIndex = 0;
    header->initialCommandIndex = 0;
    header->timedCommandIndices[0] = 0;
    header->timedCommandIndices[1] = 0;
    header->timedCommandIndices[2] = 0;
    header->timedCommandIndices[3] = 0;
    header->timedCommandIndices[4] = 0;
    header->timedCommandIndices[5] = 0;
    header->completionCommandIndex = 0;
    header->completionGate = 1;
    header->attachmentPlaybackRequested = 0;
    header->useAttachmentIntervalEndTick = 0;
    i = 0;
    goto c1;
b1:
    header->attachmentCommandIndices[i] = 0;
    i++;
c1:
    if (i < 1) goto b1;
    i = 0;
    goto c2;
b2:
    descriptor->commandResources[i] = 0;
    i++;
c2:
    if (i < 16) goto b2;
}
