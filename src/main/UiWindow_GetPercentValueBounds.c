#include "types.h"

typedef struct { s16 f1c, f1e; u16 f20, f22; } R;
extern struct { s32 pad[8]; u8 *r; } gUiWindows;

s32 UiWindow_GetPercentValueBounds(s32 *o)
{
    u8 *r = gUiWindows.r;

    if (r == 0 || o == 0) return 0;
    o[0] = *(s16 *)(r + 0x1c);
    o[1] = *(s16 *)(r + 0x1e);
    o[2] = o[0] + *(u16 *)(r + 0x20);
    o[3] = o[1] + *(u16 *)(r + 0x22);
    return 1;
}
