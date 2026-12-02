#include "types.h"

typedef struct T { u8 pad[0xc]; void (*f0c)(u32); } T;

extern s32 Obj_RunMessageChoicePrompt(T *task, u32 messageId);
extern void SaveData_SetFlag(u32 flagIndex, u32 flagValue);
extern void EventScript_ProcessSceneActionWithStatusChecks(u32 sceneAction);

s32 Scene_RunActionFourteenConfirmation(T *t)
{
    s32 r = Obj_RunMessageChoicePrompt(t, 0x90bf);
    if (r != 0) return r;
    SaveData_SetFlag(0x61a, 1);
    SaveData_SetFlag(0x639, 1);
    EventScript_ProcessSceneActionWithStatusChecks(0xe);
    return r;
}
