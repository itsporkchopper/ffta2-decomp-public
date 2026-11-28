#include "types.h"
typedef struct { u8 pad[0xc]; void (*f0c)(s32 a); } V;
extern const char gScriptBuiltinRunEventQueueAndWaitForSceneRequestArgumentFormat[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern void UnitActorManager_ClearUnitFlagRenderModes(u8 *p);
extern void Battle_DisableCursorHeightWindow(void);
extern void EventScript_RequestQueueStart(void);
extern s32 EventScript_IsQueueActive(void);
extern s32 EventScript_GetPendingSceneRequest(void);
extern void Battle_EnableCursorHeightWindow(void);
s32 ScriptBuiltin_RunEventQueueAndWaitForSceneRequest(void *self, u32 functionId)
{
    s32 a;
    s32 f, t;
    ScriptVm_ReadArguments(self, gScriptBuiltinRunEventQueueAndWaitForSceneRequestArgumentFormat, &a);
    switch (a) {
    case 0:
    case 1:
    case 2:
        break;
    case 3:
        UnitActorManager_ClearUnitFlagRenderModes(Battle_GetContext() + 0x1b8 + 0x9c00);
        f = (*(u32 *)(Battle_GetContext() + 0xc000 + 0x930) & 2) != 0;
        Battle_DisableCursorHeightWindow();
        EventScript_RequestQueueStart();
        t = 1;
    w1:
        if (EventScript_IsQueueActive() != 0) {
            ((V *)*(u32 *)(Battle_GetContext() + 0xc000 + 0x90c))->f0c(t);
            goto w1;
        }
        t = 1;
    w2:
        if (EventScript_GetPendingSceneRequest() != 2) {
            ((V *)*(u32 *)(Battle_GetContext() + 0xc000 + 0x90c))->f0c(t);
            goto w2;
        }
        if (f != 0) Battle_EnableCursorHeightWindow();
        break;
    }
    return 2;
}
