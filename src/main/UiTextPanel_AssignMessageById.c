#include "types.h"
typedef struct { u8 pad[0x81]; u8 f81; } P;
typedef struct { u32 pad[5]; void *f14; } G;
extern G gUiWindows;
extern P *UiTextPanel_FindById(u32);
extern void UiTextPanel_Hide(P *, u32);
extern s32 UiTextPanel_AssignMessageAndShow(P *, u32, u32, u32);
extern s32 UiTextPanel_FindInUseBySelectors(u32, u32);
extern P *UiTextPanel_FindUnusedSlot(u32, u32);
#pragma opt_lifetimes off
s32 UiTextPanel_AssignMessageById(u32 a, u32 b, u32 c)
{
    P *p;
    u8 i;
    if (gUiWindows.f14 == 0) return 0;
    p = UiTextPanel_FindById(b);
    if (p != 0) {
        i = p->f81;
        UiTextPanel_Hide(p, 1);
        return UiTextPanel_AssignMessageAndShow(p, b, i, c);
    }
    i = 0;
    goto cond;
body:
    if (UiTextPanel_FindInUseBySelectors(a, i) == 0) goto out;
    i++;
cond:
    if (i < 3) goto body;
out:
    if (i >= 3) return 0;
    p = UiTextPanel_FindUnusedSlot(a, c);
    if (p == 0) return 0;
    return UiTextPanel_AssignMessageAndShow(p, b, i, c);
}
