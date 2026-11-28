#include "event_script_opcode.h"
extern void EventScript_ResetActorVisibility(void);
s32 EventScript_OpShowAllActorsOpaque(EventScriptContext *self, u8 *cmd) {
    EventScript_ResetActorVisibility();
    return 0x10;
}
