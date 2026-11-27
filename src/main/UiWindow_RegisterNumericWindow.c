#include "types.h"
extern u32 data_021316b4[];
void UiWindow_RegisterNumericWindow(s32 a, u32 b) {
    if (a == 3) data_021316b4[2] = b; else data_021316b4[1] = b;
}
