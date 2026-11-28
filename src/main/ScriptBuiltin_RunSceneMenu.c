#include "types.h"
typedef struct { u8 pad[0xc]; void (*f)(s32); } Vt;
typedef struct { u8 pad[0x3dd0]; s32 f3dd0; u8 pad2[0x9db8 - 0x3dd4]; u8 f9db8[0xc000 + 0x90c - 0x9db8]; Vt *vt; u8 pad3[0x30]; s32 *f940; } G;
extern G *Battle_GetContext(void);
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern void Battle_SaveAndHideUnitWindows(Vt *, u8 *, u8 *, u8 *, u32 *, u32 *);
extern void Battle_RestoreUnitWindowSelections(Vt *, u32, u32, u8 *, u32, u32, u32);
extern void Scene_StartMenuTaskThunk(void);
extern s32 EventScript_IsSaveTaskIdleThunk(void);
extern s32 EventScript_QueryQueueNonempty(void);
extern void EventScript_RequestQueueStart(void);
s32 ScriptBuiltin_RunSceneMenu(void *vmContext, u32 functionId)
{
    u32 d, e;
    u8 c[0x10];
    u8 b1, b0;
    Battle_SaveAndHideUnitWindows(Battle_GetContext()->vt, &b1, &b0, c, &d, &e);
    Scene_StartMenuTaskThunk();
    goto c;
b:  Battle_GetContext()->vt->f(1);
c:  if (EventScript_IsSaveTaskIdleThunk() == 0) goto b;
    if (EventScript_QueryQueueNonempty() == 1) {
        EventScript_RequestQueueStart();
        for (;;) Battle_GetContext()->vt->f(1);
    }
    Battle_RestoreUnitWindowSelections(Battle_GetContext()->vt, b1, b0, c, d, e, 1);
    return 2;
}
