#include "types.h"
typedef struct { u8 pad[0xc]; void (*f0c)(s32 a); } V;
extern const char gScriptBuiltinRequestUnitStripVisibilityAndWaitArgumentFormat[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern s32 MenuGraphics_BeginUnitStripExit(void);
extern s32 MenuGraphics_InitializeCollectedUnitStrip(void);
extern void UnitSelection_WaitUntilIdle(u32 a);
extern void EventScript_SetSceneMode(s32 a);
s32 ScriptBuiltin_RequestUnitStripVisibilityAndWait(void *self, u32 functionId)
{
    s32 a;
    s32 t;
    ScriptVm_ReadArguments(self, gScriptBuiltinRequestUnitStripVisibilityAndWaitArgumentFormat, &a);
    t = 1;
    if (a == 0) {
    w:
        if (MenuGraphics_BeginUnitStripExit() == 0) {
            ((V *)*(u32 *)(Battle_GetContext() + 0xc000 + 0x90c))->f0c(t);
            goto w;
        }
        UnitSelection_WaitUntilIdle(*(u32 *)(Battle_GetContext() + 0xc000 + 0x90c));
        EventScript_SetSceneMode(0);
    } else {
    w2:
        if (MenuGraphics_InitializeCollectedUnitStrip() == 0) {
            ((V *)*(u32 *)(Battle_GetContext() + 0xc000 + 0x90c))->f0c(t);
            goto w2;
        }
    }
    return 2;
}
