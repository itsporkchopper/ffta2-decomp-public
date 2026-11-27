#include "types.h"
extern void *SystemData_GetMenuEntryDefinition();
extern void MenuWidget_DecodeEntryResultValues(void *, u32, u32);
void MenuWidget_GetEntryResultValues(u32 a, u32 b, u32 c)
{
    void *r = SystemData_GetMenuEntryDefinition();
    if (r == 0 || b == 0) {
        return;
    }
    MenuWidget_DecodeEntryResultValues(r, b, c);
}
