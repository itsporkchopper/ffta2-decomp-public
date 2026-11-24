#include "types.h"

typedef struct { u32 f0; u32 f4; u32 f8; void (*fc)(s32); } S;
extern u32 MenuText_OpenMessageWindow(u32, u32, s32, u32);
extern void UiObj_SetHitTestEnabled(u32, u32);
extern s32 Obj_GetStateById(u32);
extern void Obj_DestroyById(u32 *);

void MenuText_ShowModalMessage(S *a, u32 b, u32 c, u32 d, s8 e, u32 f)
{
    volatile u32 h;
    s32 t;
    h = MenuText_OpenMessageWindow(c, d, e, f);
    if (b != 0) UiObj_SetHitTestEnabled(b, 0);
    t = 1;
    goto cond;
body:
    a->fc(t);
cond:
    if (Obj_GetStateById(h) != 5) goto body;
    Obj_DestroyById((u32 *)&h);
    if (b == 0) return;
    UiObj_SetHitTestEnabled(b, 1);
}
