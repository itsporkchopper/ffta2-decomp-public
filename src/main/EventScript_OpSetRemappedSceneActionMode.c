#include "event_script_opcode.h"
extern void EventScript_SetSceneActionMode(u32 sceneActionMode);
s32 EventScript_OpSetRemappedSceneActionMode(EventScriptContext *self, u8 *command) {
    u32 sceneActionMode = 4;
    switch (command[2]) {
    case 2: sceneActionMode = 2;
    case 4: if (sceneActionMode) break; break;
    case 8: sceneActionMode = 3; break;
    case 9: sceneActionMode = 9; break;
    }
    EventScript_SetSceneActionMode((u8)sceneActionMode);
    return 0x10;
}
