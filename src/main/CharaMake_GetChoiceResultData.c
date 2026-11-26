#include "types.h"

extern u8 *SystemData_GetTable(u32 id);

u8 *CharaMake_GetChoiceResultData(s32 idx)
{
    u8 *t = SystemData_GetTable(44);
    if (t == 0) {
        return 0;
    }
    if (idx < 0) {
        idx = 0;
    } else if (idx > 26) {
        idx = 26;
    }
    return t + (idx) * 16;
}
