#include "types.h"

extern u8 data_ov007_02142970[];
extern u8 *SystemData_GetMenuEntryDefinition(u32 a);

u32 MenuWidget_IsEntryCancellationAllowed(u32 a, u32 b)
{
    u8 *p;
    if (b != 0 && data_ov007_02142970[0] != 0) {
        return 0;
    }
    p = SystemData_GetMenuEntryDefinition(a);
    if (p == 0) {
        return 0;
    }
    return p[0] != 1;
}
