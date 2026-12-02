#include "menu_widget_kinds.h"
extern u32 ResourceLoad_GetStringTable(u32 group, u32 key);
void MenuWidget_GetCompositeStringTable(MenuWidgetCompositeMenu *compositeMenu, u32 *stringTableOut, u32 *q)
{
    u32 stringTable = ResourceLoad_GetStringTable((u32)compositeMenu->resourceLoadGroup, compositeMenu->stringTableResourceKey) + 2;
    if (stringTableOut != 0) *stringTableOut = stringTable;
    if (q != 0) *q = 0;
}
