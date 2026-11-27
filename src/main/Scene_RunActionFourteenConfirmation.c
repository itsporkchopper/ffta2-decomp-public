#include "types.h"

typedef struct T { u8 pad[0xc]; void (*f0c)(u32); } T;

extern s32 Obj_RunMessageChoicePrompt(T *t, u32 a);
extern void SaveData_SetFlag(u32 a, u32 b);
extern void EventScript_ProcessSceneActionWithStatusChecks(u32 a);

s32 Scene_RunActionFourteenConfirmation(T *t)
{
    s32 r = Obj_RunMessageChoicePrompt(t, 0x90bf);
    if (r != 0) return r;
    SaveData_SetFlag(0x61a, 1);
    SaveData_SetFlag(0x639, 1);
    EventScript_ProcessSceneActionWithStatusChecks(0xe);
    return r;
}
