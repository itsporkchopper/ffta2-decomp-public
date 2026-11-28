#include "event_script_opcode.h"
extern void EventScript_CreateEffectPositionOffsetTask(void);
s32 EventScript_OpCreateEfxOffsetMoveTask(EventScriptContext *context, u8 *command) { EventScript_CreateEffectPositionOffsetTask(); return 0x13; }
