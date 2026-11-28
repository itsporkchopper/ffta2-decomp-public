#include "event_script_opcode.h"
extern void EventScript_SetSceneActionMode(u32 a);
s32 EventScript_OpSetRemappedSceneActionMode(EventScriptContext *self, u8 *p) {
    u32 v = 4;
    switch (p[2]) {
    case 2: v = 2;
    case 4: if (v) break; break;
    case 8: v = 3; break;
    case 9: v = 9; break;
    }
    EventScript_SetSceneActionMode((u8)v);
    return 0x10;
}
