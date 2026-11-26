#include "types.h"

extern u32 MenuWidget_GetTextChoiceCount(u32 a);
extern u32 MenuWidget_CollectTextChoiceElements(u8 *p, u32 *out);

#pragma opt_propagation off
typedef struct { u32 pad[2]; u32 pad2 : 27; u32 f : 1; } MenuWidgetChoiceElementFlagAccess;

void MenuWidget_SetTextChoiceSelection(u8 *window, u32 selectionIndex)
{
    u32 choiceElements[3];
    u32 choiceCount; s32 choiceIndex;
    if (window == 0) return;
    if (selectionIndex >= MenuWidget_GetTextChoiceCount(window[0x1c8])) return;
    window[0x1c9] = selectionIndex;
    choiceCount = MenuWidget_CollectTextChoiceElements(window, choiceElements);
    if (choiceCount < 2) return;
    choiceIndex = 0;
    goto cond;
body:
    { u32 notSelected = choiceIndex == selectionIndex ? 0 : (notSelected = 0, 1); ((MenuWidgetChoiceElementFlagAccess *)choiceElements[choiceIndex])->f = notSelected; }
    choiceIndex++;
cond:
    if (choiceIndex < (s32)choiceCount) goto body;
}
