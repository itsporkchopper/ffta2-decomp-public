#include "types.h"
extern u8 gMenuWidgetResourceSource[];
void MenuWidget_SetVariantSelector(u8 variantSelector)
{
    gMenuWidgetResourceSource[1] = variantSelector;
}
