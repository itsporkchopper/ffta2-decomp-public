#include "types.h"
extern u8 *func_020f4b70(u32 id);
extern void SaveData_SetFlag(u32 v, u32 f);
void func_020f4e9c(u32 id)
{
    u8 *p = func_020f4b70(id);
    u32 i;
    u32 old = *p;
    if (old != 0) {
        i = 0;
        *p = 0;
        goto cond;
body:
        {
            u8 *q = func_020f4b70((u16)i);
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
