#include "ui_element.h"

void UiText_SetAlignment(UiTextElement *textElement, u32 alignment)
{
    textElement->header.textAlignment = alignment;
}
