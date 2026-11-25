#include "types.h"
typedef struct { u32 pad[5]; void *f14; } G;
extern G gUiWindows;
extern void *UiTextPanel_FindById(s32);
extern s32 UiTextPanel_GetStateCode(void *);
s32 UiTextPanel_GetStateById(s32 a)
{
    void *p;
    if (gUiWindows.f14 == 0) return 0;
    p = UiTextPanel_FindById(a);
    if (p == 0) return 0;
    return UiTextPanel_GetStateCode(p);
}
