#include "types.h"
#pragma opt_strength_reduction off

typedef struct ResourceLoadDescriptor { u8 type; u8 allocationHeapId; u16 pad; u32 value; } ResourceLoadDescriptor;
typedef struct ResourceLoadEntry { u8 type; u8 p1; u8 allocationHeapId; u8 p3; u32 v; u32 w; u32 auxiliaryValue; } ResourceLoadEntry;
typedef struct ResourceLoadGroupView {
    u8 pad0[0x7c];
    u32 completionReceiver;
    u32 destroyRequested : 1;
    u32 restoresCommonBanks : 1;
    u32 rest : 30;
    u8 completed;
    u8 entryCount;
} ResourceLoadGroupView;

extern void ResourceLoad_Cleanup(ResourceLoadGroupView *group);
extern void UiObj_Destroy(ResourceLoadGroupView *object);
extern ResourceLoadGroupView *ResourceLoad_StartWithPayload(ResourceLoadDescriptor *descriptors, u32 n, u32 receiver, u32 payload);

ResourceLoadGroupView *ResourceLoad_ReleaseAndRestoreDisplacedCommonBanks(ResourceLoadGroupView *group)
{
    ResourceLoadDescriptor descriptors[4];
    u8 descriptorCount = 0;
    u32 receiver;
    ResourceLoadEntry *entries;
    s32 i;
    ResourceLoadGroupView *restartedGroup;
    if (group == 0) return 0;
    if (group->completed != 1) {
        group->destroyRequested = 1;
        return 0;
    }
    i = descriptorCount;
    receiver = group->completionReceiver;
    goto cond;
body:
    entries = (ResourceLoadEntry *)((u8 *)group + 0x94);
    {
        ResourceLoadEntry *entry = &entries[i];
        if (entries[i].type == 9 && entry->auxiliaryValue != 0) {
            if (descriptorCount < 4) {
                *(u8 *)((u8 *)descriptors + descriptorCount * 8) = 9;
                *(u8 *)((u8 *)descriptors + 1 + descriptorCount * 8) = entry->allocationHeapId;
                *(u32 *)((u8 *)descriptors + 4 + descriptorCount * 8) = entry->auxiliaryValue;
            }
            descriptorCount++;
        }
    }
    i++;
cond:
    if (i < group->entryCount) goto body;
    ResourceLoad_Cleanup(group);
    UiObj_Destroy(group);
    if (descriptorCount == 0) return 0;
    restartedGroup = ResourceLoad_StartWithPayload(descriptors, descriptorCount, receiver, 0);
    if (restartedGroup == 0) return 0;
    restartedGroup->restoresCommonBanks = 1;
    return restartedGroup;
}
