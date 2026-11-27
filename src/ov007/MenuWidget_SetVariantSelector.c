#include "types.h"
extern u8 gMenuWidgetResourceSource[];
void MenuWidget_SetVariantSelector(u8 v)
{
    gMenuWidgetResourceSource[1] = v;
}
