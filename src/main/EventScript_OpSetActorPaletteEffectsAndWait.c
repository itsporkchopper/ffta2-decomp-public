#include "event_script_opcode.h"
typedef struct { u32 p0[2]; u32 f8; u32 pc[4]; void *f1c; } S;
extern void Battle_SetActorPaletteEffectsEnabled(u32 a);
extern void UnitActor_RequestStatusIconFadeIn(void);
extern void UnitActor_RequestStatusIconFadeOut(void);
extern void Battle_IsActorPaletteEffectWaitGateClear(void);
s32 EventScript_OpSetActorPaletteEffectsAndWait(EventScriptContext *opcodeContext, u8 *command) {
    S *scriptView = (S *)opcodeContext;
    Battle_SetActorPaletteEffectsEnabled(command[2] != 0);
    if (command[2] != 0) UnitActor_RequestStatusIconFadeIn(); else UnitActor_RequestStatusIconFadeOut();
    scriptView->f1c = Battle_IsActorPaletteEffectWaitGateClear;
    return 0x15;
}
