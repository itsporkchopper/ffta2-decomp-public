#include "types.h"
extern u32 gMenuWidgetResourceSource[];
void MenuWidget_SetEntryFlowMode(u32 v)
{
    gMenuWidgetResourceSource[1] = v;
}
