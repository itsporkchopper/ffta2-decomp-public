#include "ui_element.h"

UiElementDescriptor *UiLayout_GetElementData(UiLayoutHeader *layout)
{
    return (UiElementDescriptor *)(layout + 1);
}
