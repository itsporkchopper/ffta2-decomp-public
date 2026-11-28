#include "event_script_opcode.h"
extern void Sound_PlayMenuEffect(u32 a);
s32 EventScript_OpPlayMenuEffect(EventScriptContext *self, u8 *p) {
    Sound_PlayMenuEffect(p[2]);
    return 0x10;
}
