#include "types.h"
typedef struct { u8 p[0x63]; u8 b63; } C;
extern C *SystemData_GetMenuEntryDefinition(u32 id);
u32 MenuWidget_GetEntryInitialDayCountdown(u32 id)
{
    C *c = SystemData_GetMenuEntryDefinition(id);
    if (c != 0) return c->b63;
    return 0;
}
