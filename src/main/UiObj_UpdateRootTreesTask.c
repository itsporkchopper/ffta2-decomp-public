#include "types.h"
extern void UiObj_UpdateRootTrees(u32 processingSelector);
void UiObj_UpdateRootTreesTask(void)
{
    UiObj_UpdateRootTrees(1);
}
