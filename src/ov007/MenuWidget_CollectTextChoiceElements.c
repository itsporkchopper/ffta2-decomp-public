#include "menu_widget_kinds.h"

extern u32 MenuWidget_GetTextChoiceCount(u32 i);
extern u32 UiElement_FindById(void *elementStorage, u32 i);

u32 MenuWidget_CollectTextChoiceElements(MenuWidgetTextChoice *window, u32 *choiceElements)
{
    u32 choiceCount = MenuWidget_GetTextChoiceCount(window->presetIndex);
    if (choiceCount == 2) {
        choiceElements[0] = UiElement_FindById(&window->widget.object.elementStorage, 4);
        choiceElements[1] = UiElement_FindById(&window->widget.object.elementStorage, 6);
        choiceElements[2] = UiElement_FindById(&window->widget.object.elementStorage, 5);
    } else if (choiceCount == 3) {
        choiceElements[0] = UiElement_FindById(&window->widget.object.elementStorage, 4);
        choiceElements[1] = UiElement_FindById(&window->widget.object.elementStorage, 5);
        choiceElements[2] = UiElement_FindById(&window->widget.object.elementStorage, 6);
    } else {
        choiceCount = 0;
    }
    return choiceCount;
}
