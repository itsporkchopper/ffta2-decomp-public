#include "types.h"
typedef struct { u8 p0[3]; u8 f3 : 1; u8 pad[0x5c]; u16 h60; } S;
extern S *SystemData_GetMenuEntryDefinition();
u32 MenuWidget_GetEntryGridOrder(u32 x)
{
    S *s;
    if (x >= 0x200) {
        return 0xffff;
    }
    s = SystemData_GetMenuEntryDefinition();
    if (s == 0) {
        return 0xffff;
    }
    if (s->f3 == 0) {
        return 0xffff;
    }
    return s->h60;
}
