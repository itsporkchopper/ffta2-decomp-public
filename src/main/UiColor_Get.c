#include "types.h"
extern struct { s16 f0; s16 pad; u16 pad2; u16 pad3; u16 *f8; } gUiMenuColorCount;
u16 UiColor_Get(s32 colorIndex)
{
    if (colorIndex >= gUiMenuColorCount.f0 || colorIndex < 0) return 0;
    return gUiMenuColorCount.f8[colorIndex];
}
