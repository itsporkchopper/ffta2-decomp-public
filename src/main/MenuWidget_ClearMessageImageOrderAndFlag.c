#include "types.h"
extern u8 *MenuWidget_GetMessageImageOrderStorage(u32 id);
extern void SaveData_SetFlag(u32 v, u32 f);
void MenuWidget_ClearMessageImageOrderAndFlag(u32 id)
{
    u8 *p = MenuWidget_GetMessageImageOrderStorage(id);
    u32 i;
    u32 old = *p;
    if (old != 0) {
        i = 0;
        *p = 0;
        goto cond;
body:
        {
            u8 *q = MenuWidget_GetMessageImageOrderStorage((u16)i);
            u32 v = *q;
            if (v != 0) {
                if (v > old) *q = v - 1;
            }
            i++;
        }
cond:
        if ((s32)i < 0x80) goto body;
    }
    SaveData_SetFlag((u16)(id + 0x204), 0);
}
