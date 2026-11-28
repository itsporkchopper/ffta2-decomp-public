#include "event_script_opcode.h"
typedef struct { u32 p0[2]; u32 f8; u32 pc[4]; void *f1c; } S;
extern s32 Sound_HasCommonBank(u32 a);
extern void Sound_RequestCommonBanks(u32 a);
s32 EventScript_OpLoadCommonSoundBank(EventScriptContext *opcodeContext, u8 *a) {
    S *s = (S *)opcodeContext;
    u32 n = 1;
    if (a[2] != 0) n = 2;
    if (Sound_HasCommonBank(n) != 0) return 0x10;
    Sound_RequestCommonBanks(n);
    s->f8 = n;
    return 0x28;
}
