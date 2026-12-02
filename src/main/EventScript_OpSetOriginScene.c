#include "event_script_context.h"
extern u32 Battle_GetContext(void);
extern void Battle_SetActorPaletteTintMode(s32);
extern u16 EventScript_GetDefaultOriginSceneId(void);
extern void EventScript_SetOriginSceneSelector(u32);
extern void EventScript_SetOriginSceneId(s32);
extern void Battle_StartActorResourceRefreshTask(void);
extern s32 Battle_IsActorResourceRefreshTaskAbsent(void);
s32 EventScript_OpSetOriginScene(EventScriptContext *opcodeContext, u8 *command)
{
    s32 originSceneId;
    if (Battle_GetContext() != 0) Battle_SetActorPaletteTintMode(0);
    switch (command[2]) {
    case 2: originSceneId = 2; break;
    case 3: originSceneId = 5; break;
    case 4: originSceneId = 4; break;
    case 5: originSceneId = 6; break;
    case 6: originSceneId = 8; break;
    case 8: originSceneId = 3; break;
    case 9: originSceneId = 9; break;
    case 11: originSceneId = 10; break;
    case 10: originSceneId = 3; break;
    case 0xff: originSceneId = EventScript_GetDefaultOriginSceneId(); break;
    }
    EventScript_SetOriginSceneSelector(command[2]);
    EventScript_SetOriginSceneId(originSceneId);
    if (originSceneId != 2) return 0x10;
    Battle_StartActorResourceRefreshTask();
    opcodeContext->waitPredicate = Battle_IsActorResourceRefreshTaskAbsent;
    return 0x15;
}
