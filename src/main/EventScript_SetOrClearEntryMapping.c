#include "types.h"

extern void MenuWidget_ClearEntryMappingIfAllowed(void);
extern void MenuWidget_SetEntryMappingIfAllowed(void);

void EventScript_SetOrClearEntryMapping(s32 a, s32 b)
{
    if (a == 0) return;
    if (b == 0xff) {
        MenuWidget_ClearEntryMappingIfAllowed();
    } else {
        MenuWidget_SetEntryMappingIfAllowed();
    }
}
