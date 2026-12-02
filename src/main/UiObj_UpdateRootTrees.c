#include "types.h"
extern void UiResource_UpdateLoadRequests(u32 a);
extern void UiObj_UpdateTreesAndReleasePending(u32 processingSelector);
extern void UiObj_DispatchInputToActiveTrees(u32 processingSelector);
extern void UiObj_UpdateOrderingAndVisibility(u32 processingSelector);
void UiObj_UpdateRootTrees(u32 processingSelector)
{
    UiResource_UpdateLoadRequests(processingSelector);
    UiObj_UpdateTreesAndReleasePending(processingSelector);
    UiObj_DispatchInputToActiveTrees(processingSelector);
    UiObj_UpdateOrderingAndVisibility(processingSelector);
}
