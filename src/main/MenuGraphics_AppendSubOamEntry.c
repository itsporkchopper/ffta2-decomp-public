#include "types.h"
typedef struct { u32 a, b; } P8;
extern P8 *SubOam_GetBuffer(void);
extern s32 func_02102a1c(void);
extern void MenuGraphics_AdvanceSubOamCursor(void);
void MenuGraphics_AppendSubOamEntry(P8 *s)
{
    P8 *t = SubOam_GetBuffer();
    s32 n = func_02102a1c();
    P8 q = *s;
    t[n] = q;
    MenuGraphics_AdvanceSubOamCursor();
}
