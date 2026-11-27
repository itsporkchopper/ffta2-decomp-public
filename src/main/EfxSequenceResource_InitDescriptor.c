#include "types.h"

typedef struct {
    u8 resourceIndex, initialCommandIndex, timedCommandIndex0, timedCommandIndex1, timedCommandIndex2, timedCommandIndex3, timedCommandIndex4, timedCommandIndex5, completionCommandIndex;
    u8 attachmentCommandIndex[1];
    u8 selectorMap[11];
    u8 f15;
    u8 attachmentPlaybackRequested : 1;
    u8 useAttachmentIntervalEndTick : 1;
    u8 pad17[1];
    u16 initialCommandTriggerTick, timedCommandTriggerTick0, timedCommandTriggerTick1, timedCommandTriggerTick2, timedCommandTriggerTick3, timedCommandTriggerTick4, timedCommandTriggerTick5, firstAttachmentTriggerTick, h28, attachmentIntervalEndTick;
    void *commandResources[16];
} EfxSequenceDescriptorInitializationView;

void EfxSequenceResource_InitDescriptor(EfxSequenceDescriptorInitializationView *descriptor)
{
    s32 i;
    descriptor->initialCommandTriggerTick = 0;
    descriptor->timedCommandTriggerTick0 = 0;
    descriptor->timedCommandTriggerTick1 = 0;
    descriptor->timedCommandTriggerTick2 = 0;
    descriptor->timedCommandTriggerTick3 = 0;
    descriptor->timedCommandTriggerTick4 = 0;
    descriptor->timedCommandTriggerTick5 = 0;
    descriptor->firstAttachmentTriggerTick = 0;
    descriptor->attachmentIntervalEndTick = 0;
    descriptor->h28 = 0;
    descriptor->resourceIndex = 0;
    descriptor->initialCommandIndex = 0;
    descriptor->timedCommandIndex0 = 0;
    descriptor->timedCommandIndex1 = 0;
    descriptor->timedCommandIndex2 = 0;
    descriptor->timedCommandIndex3 = 0;
    descriptor->timedCommandIndex4 = 0;
    descriptor->timedCommandIndex5 = 0;
    descriptor->completionCommandIndex = 0;
    descriptor->f15 = 1;
    descriptor->attachmentPlaybackRequested = 0;
    descriptor->useAttachmentIntervalEndTick = 0;
    i = 0;
    goto c1;
b1:
    descriptor->attachmentCommandIndex[i] = 0;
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
