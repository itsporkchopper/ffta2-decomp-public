#include "types.h"

typedef struct T { u8 pad[0xc]; void (*f0c)(u32); } T;

extern s32 Obj_RunMessageChoicePrompt(T *task, u32 messageId);
extern void EventScript_ClearQueueAndProcessSceneAction(void);

s32 Scene_RunQueuedActionConfirmation(T *t)
{
    s32 r = Obj_RunMessageChoicePrompt(t, 0x90c0);
    if (r != 0) return r;
    EventScript_ClearQueueAndProcessSceneAction();
    return r;
}
