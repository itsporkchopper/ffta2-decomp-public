#include "types.h"

typedef struct { u32 f0; u32 f4; u32 f8; void (*yieldCallback)(s32); } S;
extern u32 MenuText_OpenMessageWindow(u32, u32, s32, u32);
extern void UiObj_SetHitTestEnabled(u32, u32);
extern s32 Obj_GetStateById(u32);
extern void Obj_DestroyById(u32 *);

void MenuText_ShowModalMessage(S *task, u32 parentWidget, u32 messageId, u32 d, s8 soundControl, u32 titleSelector)
{
    volatile u32 messageObjectId;
    s32 t;
    messageObjectId = MenuText_OpenMessageWindow(messageId, d, soundControl, titleSelector);
    if (parentWidget != 0) UiObj_SetHitTestEnabled(parentWidget, 0);
    t = 1;
    goto cond;
body:
    task->yieldCallback(t);
cond:
    if (Obj_GetStateById(messageObjectId) != 5) goto body;
    Obj_DestroyById((u32 *)&messageObjectId);
    if (parentWidget == 0) return;
    UiObj_SetHitTestEnabled(parentWidget, 1);
}
