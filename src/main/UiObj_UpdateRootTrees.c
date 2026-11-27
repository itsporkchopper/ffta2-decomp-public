#include "types.h"
extern void UiResource_UpdateLoadRequests(u32 a);
extern void func_020b2968(u32 a);
extern void func_020b2aac(u32 a);
extern void UiObj_UpdateOrderingAndVisibility(u32 a);
void UiObj_UpdateRootTrees(u32 a)
{
    UiResource_UpdateLoadRequests(a);
    func_020b2968(a);
    func_020b2aac(a);
    UiObj_UpdateOrderingAndVisibility(a);
}
