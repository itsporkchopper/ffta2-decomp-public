#include "types.h"

typedef struct ResourceLoadGroupView {
    u32 pad[0x20];
    u32 destroyRequested : 1;
    u32 rest : 31;
    u8 completed;
} ResourceLoadGroupView;

extern void UiObj_Destroy(ResourceLoadGroupView *object);

void ResourceLoad_RequestDestroy(ResourceLoadGroupView *group)
{
    if (group == 0) return;
    if (group->completed == 1) {
        UiObj_Destroy(group);
        return;
    }
    group->destroyRequested = 1;
}
