#include "menu_widget_kinds.h"

extern u32 MenuWidget_GetTextChoiceCount(u32 presetIndex);
extern u32 MenuWidget_CollectTextChoiceElements(MenuWidgetTextChoice *window, u32 *choiceElementsOut);

#pragma opt_propagation off
typedef struct { u32 pad[2]; u32 pad2 : 27; u32 dimmed : 1; } MenuWidgetChoiceElementFlagAccess;

void MenuWidget_SetTextChoiceSelection(MenuWidgetTextChoice *window, u32 selectionIndex)
{
    u32 choiceElements[3];
    u32 choiceCount; s32 choiceIndex;
    if (window == 0) return;
    if (selectionIndex >= MenuWidget_GetTextChoiceCount(window->presetIndex)) return;
    window->selectedIndex = selectionIndex;
    choiceCount = MenuWidget_CollectTextChoiceElements(window, choiceElements);
    if (choiceCount < 2) return;
    choiceIndex = 0;
    goto cond;
body:
    { u32 notSelected = choiceIndex == selectionIndex ? 0 : (notSelected = 0, 1); ((MenuWidgetChoiceElementFlagAccess *)choiceElements[choiceIndex])->dimmed = notSelected; }
    choiceIndex++;
cond:
    if (choiceIndex < (s32)choiceCount) goto body;
}
