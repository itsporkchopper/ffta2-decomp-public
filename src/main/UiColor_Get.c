#include "types.h"
extern struct { s16 f0; s16 pad; u16 pad2; u16 pad3; u16 *f8; } gUiMenuColorCount;
u16 UiColor_Get(s32 a)
{
    if (a >= gUiMenuColorCount.f0 || a < 0) return 0;
    return gUiMenuColorCount.f8[a];
}
