#include "event_script_context.h"
extern s32 Sound_HasCommonBank(u32 bankMask);
extern void Sound_RequestCommonBanks(u32 bankMask);
s32 EventScript_OpLoadCommonSoundBank(EventScriptContext *opcodeContext, u8 *command) {
    u32 bankMask = 1;
    if (command[2] != 0) bankMask = 2;
    if (Sound_HasCommonBank(bankMask) != 0) return 0x10;
    Sound_RequestCommonBanks(bankMask);
    opcodeContext->waitValue = bankMask;
    return 0x28;
}
