#include "types.h"
extern u8 *data_02131b7c;
extern void UiObj_RequestDestroy(u8 *);
void MenuWidget_RequestTimedEntryFlowDestroy(void)
{
    if (data_02131b7c == 0) return;
    UiObj_RequestDestroy(data_02131b7c);
}
