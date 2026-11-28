#include "types.h"
extern u32 gMenuWidgetResourceSource[];
void MenuWidget_SetEntryFlowMode(u32 entryFlowMode)
{
    gMenuWidgetResourceSource[1] = entryFlowMode;
}
