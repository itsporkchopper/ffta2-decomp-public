#include "types.h"
extern u32 data_021316b4[];
u32 UiWindow_GetNumericWindowForDisplayType(s32 a) {
    if (a == 3) return data_021316b4[2]; else return data_021316b4[1];
}
