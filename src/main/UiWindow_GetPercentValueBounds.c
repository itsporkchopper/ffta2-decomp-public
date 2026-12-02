#include "types.h"

typedef struct { s16 f1c, f1e; u16 f20, f22; } R;
extern struct { s32 pad[8]; u8 *r; } gUiWindows;

s32 UiWindow_GetPercentValueBounds(s32 *boundsOut)
{
    u8 *percentValueWindow = gUiWindows.r;

    if (percentValueWindow == 0 || boundsOut == 0) return 0;
    boundsOut[0] = *(s16 *)(percentValueWindow + 0x1c);
    boundsOut[1] = *(s16 *)(percentValueWindow + 0x1e);
    boundsOut[2] = boundsOut[0] + *(u16 *)(percentValueWindow + 0x20);
    boundsOut[3] = boundsOut[1] + *(u16 *)(percentValueWindow + 0x22);
    return 1;
}
