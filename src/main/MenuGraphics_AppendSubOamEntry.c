#include "types.h"
typedef struct { u32 a, b; } P8;
extern P8 *SubOam_GetBuffer(void);
extern s32 MenuGraphics_GetSubOamCursor(void);
extern void MenuGraphics_AdvanceSubOamCursor(void);
void MenuGraphics_AppendSubOamEntry(P8 *s)
{
    P8 *t = SubOam_GetBuffer();
    s32 n = MenuGraphics_GetSubOamCursor();
    P8 q = *s;
    t[n] = q;
    MenuGraphics_AdvanceSubOamCursor();
}
