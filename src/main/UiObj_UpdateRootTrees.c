#include "types.h"
extern void UiResource_UpdateLoadRequests(u32 a);
extern void UiObj_UpdateTreesAndReleasePending(u32 a);
extern void UiObj_DispatchInputToActiveTrees(u32 a);
extern void UiObj_UpdateOrderingAndVisibility(u32 a);
void UiObj_UpdateRootTrees(u32 a)
{
    UiResource_UpdateLoadRequests(a);
    UiObj_UpdateTreesAndReleasePending(a);
    UiObj_DispatchInputToActiveTrees(a);
    UiObj_UpdateOrderingAndVisibility(a);
}
