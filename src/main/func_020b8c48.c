#include "types.h"

extern s32 *Battle_GetUnitTable(void);

void func_020b8c48(s32 x)
{
    s32 *t = Battle_GetUnitTable();
    s32 i;
    if (x == 0) {
        return;
    }
    i = 0;
    goto cond;
body:
    if (x == t[i]) {
            t[i] = 0;
            return;
        }
    i++;
cond:
    if (i < 18) goto body;
}
