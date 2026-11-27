#include "types.h"

typedef struct {
    u8 pad[0x21];
    u8 v;
} S;
extern S *SystemData_GetMenuEntryDefinition(void);
extern s32 SystemData_GetTable(u32 a);
extern u8 *SystemData_GetWorldMapAreaNodeRange(u32 a);

u8 MenuWidget_FindEntryMessageOffset(void)
{
    S *s = SystemData_GetMenuEntryDefinition();
    s32 i;
    if (SystemData_GetTable(0xb) == 0 || SystemData_GetTable(8) == 0) {
        return 0;
    }
    i = 1;
    goto cond;
body:
    {
        u8 *e = SystemData_GetWorldMapAreaNodeRange(i);
        u8 v = s->v;
        if (v >= e[1] && v <= e[2]) {
            return i;
        }
    }
    i++;
cond:
    if (i < 0x15) goto body;
    return 0;
}
