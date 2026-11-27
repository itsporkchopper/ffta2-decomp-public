#include "types.h"
typedef struct { u8 pad0[0x7c]; u32 w7c; u8 pad[1]; u8 f81; u16 h82; u8 pad2[2]; s8 s86; } P;
typedef struct { u32 pad[5]; void *f14; } G;
extern G gUiWindows;
extern P *UiTextPanel_FindInUseBySelectors(s32, u32);
extern P *UiTextPanel_FindById(s32);
extern P *UiTextPanel_FindUnusedSlot(s32, u32);
extern void UiTextPanel_Hide(P *, u32);
extern s32 UiTextPanel_GetStateCode(P *);
extern s32 UiTextPanel_AssignMessageAndShow(P *, s32, u32, u32);
s32 UiTextPanel_Show(s32 a, s32 b, u32 c, u32 d)
{
    P *q;
    if (gUiWindows.f14 == 0) return 0;
    if (b == -1) return 0;
    q = UiTextPanel_FindInUseBySelectors(a, d);
    if (q != 0) {
        if (q->w7c == b && q->h82 == c && q->s86 == a && q->f81 == d) {
            if (UiTextPanel_GetStateCode(q) < 5) return 1;
        }
        UiTextPanel_Hide(q, 1);
    }
    q = UiTextPanel_FindById(b);
    if (q != 0) UiTextPanel_Hide(q, 1);
    q = UiTextPanel_FindUnusedSlot(a, c);
    if (q == 0) return 0;
    return UiTextPanel_AssignMessageAndShow(q, b, d, c);
}
