#include "types.h"

extern s32 *Battle_GetUnitTable(void);

void func_020b8c0c(s32 x)
{
    s32 *t = Battle_GetUnitTable();
    s32 i;
    if (x == 0) {
        return;
    }
    i = 0;
    goto cond;
body:
    if (t[i] == 0) {
            t[i] = x;
            return;
        }
    i++;
cond:
    if (i < 18) goto body;
}
