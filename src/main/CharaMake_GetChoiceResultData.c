#include "unit_data.h"

CharaMakeChoiceResultData *CharaMake_GetChoiceResultData(s32 idx)
{
    CharaMakeChoiceResultData *t = SystemData_GetTable(SYSTEM_DATA_CHARA_MAKE_CHOICE_RESULT);
    if (t == 0) {
        return 0;
    }
    if (idx < 0) {
        idx = 0;
    } else if (idx > 26) {
        idx = 26;
    }
    return &t[idx];
}
