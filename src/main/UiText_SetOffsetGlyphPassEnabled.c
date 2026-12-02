#include "ui_element.h"

void UiText_SetOffsetGlyphPassEnabled(UiTextElement *textElement, BOOL enabled)
{
    textElement->header.offsetGlyphPassEnabled = (enabled != 0);
}
