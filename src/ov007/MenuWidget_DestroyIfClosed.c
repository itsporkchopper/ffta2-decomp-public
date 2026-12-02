#include "types.h"
extern s32 MenuWidget_IsClosed(void *widget);
extern void MenuWidget_Destroy(void *widget);
void *MenuWidget_DestroyIfClosed(void *widget)
{
    if (widget == 0) return 0;
    if (MenuWidget_IsClosed(widget) == 0) return widget;
    MenuWidget_Destroy(widget);
    return 0;
}
