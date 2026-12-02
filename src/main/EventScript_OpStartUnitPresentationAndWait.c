#include "event_script_context.h"
extern void BattleVisual_StartUnitPresentationTask(u32 a, u32 b);
extern BOOL BattleVisual_IsPresentationTaskIdle(void);
s32 EventScript_OpStartUnitPresentationAndWait(EventScriptContext *opcodeContext, u8 *command) {
 u32 f;
 switch (command[2]) { default: f = 0; break; case 0: f = 1; }
 BattleVisual_StartUnitPresentationTask(1, f);
 opcodeContext->waitPredicate = BattleVisual_IsPresentationTaskIdle;
 return 0x2a;
}
