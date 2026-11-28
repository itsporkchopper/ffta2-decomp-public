#include "types.h"
extern u8 gMenuWidgetResourceSource[];
void MenuWidget_SetResourceSource(u8 resourceSource)
{
    gMenuWidgetResourceSource[0] = resourceSource;
}
