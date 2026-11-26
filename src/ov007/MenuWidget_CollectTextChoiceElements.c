#include "types.h"

extern u32 MenuWidget_GetTextChoiceCount(u32 a);
extern u32 UiElement_FindById(void *p, u32 i);

u32 MenuWidget_CollectTextChoiceElements(u8 *window, u32 *out)
{
    u32 choiceCount = MenuWidget_GetTextChoiceCount(window[0x1c8]);
    if (choiceCount == 2) {
        out[0] = UiElement_FindById(window + 0x24, 4);
        out[1] = UiElement_FindById(window + 0x24, 6);
        out[2] = UiElement_FindById(window + 0x24, 5);
    } else if (choiceCount == 3) {
        out[0] = UiElement_FindById(window + 0x24, 4);
        out[1] = UiElement_FindById(window + 0x24, 5);
        out[2] = UiElement_FindById(window + 0x24, 6);
    } else {
        choiceCount = 0;
    }
    return choiceCount;
}
