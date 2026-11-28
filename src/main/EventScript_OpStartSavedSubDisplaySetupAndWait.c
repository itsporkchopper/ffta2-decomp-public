#include "event_script_opcode.h"
extern void EventScript_StartSavedSubDisplaySetup(void);
extern void Scene_RequestCommonResources(void);
s32 EventScript_OpStartSavedSubDisplaySetupAndWait(EventScriptContext *self, u8 *cmd) {
    EventScript_StartSavedSubDisplaySetup();
    Scene_RequestCommonResources();
    return 0x21;
}
