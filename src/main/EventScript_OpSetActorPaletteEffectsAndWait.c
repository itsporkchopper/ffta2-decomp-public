#include "event_script_context.h"
extern void Battle_SetActorPaletteEffectsEnabled(u32 enabled);
extern void UnitActor_RequestStatusIconFadeIn(void);
extern void UnitActor_RequestStatusIconFadeOut(void);
extern BOOL Battle_IsActorPaletteEffectWaitGateClear(void);
s32 EventScript_OpSetActorPaletteEffectsAndWait(EventScriptContext *opcodeContext, u8 *command) {
    Battle_SetActorPaletteEffectsEnabled(command[2] != 0);
    if (command[2] != 0) UnitActor_RequestStatusIconFadeIn(); else UnitActor_RequestStatusIconFadeOut();
    opcodeContext->waitPredicate = Battle_IsActorPaletteEffectWaitGateClear;
    return 0x15;
}
