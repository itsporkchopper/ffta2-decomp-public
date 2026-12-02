#include "event_script_opcode.h"
extern void Sound_PlayMenuEffect(u32 effectId);
s32 EventScript_OpPlayMenuEffect(EventScriptContext *self, u8 *command) {
    Sound_PlayMenuEffect(command[2]);
    return 0x10;
}
