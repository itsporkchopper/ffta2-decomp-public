#include "ui_element.h"

extern void UiText_ReleaseElementData();

void UiText_Clear(UiTextElement *textElement)
{
    UiText_ReleaseElementData(textElement);
}
