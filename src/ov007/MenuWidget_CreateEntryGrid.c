#include "types.h"

extern void MenuWidget_SetCompositeListElementsVisible(u32 v);
extern void UiObj_Create(u32 a, u32 b, void *fn, void *args);
extern void MenuWidget_HandleEntryGridMessage(void);

void MenuWidget_CreateEntryGrid(u32 a, u32 b)
{
    u32 args[3];
    args[1] = a;
    args[2] = b;
    MenuWidget_SetCompositeListElementsVisible(1);
    UiObj_Create(0, 0x734, MenuWidget_HandleEntryGridMessage, args);
}
