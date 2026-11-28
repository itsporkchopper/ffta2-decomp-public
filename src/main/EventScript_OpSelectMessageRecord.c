#include "event_script_opcode.h"
extern u8 *SaveData_GetSceneLoadParameters(void);
s32 EventScript_OpSelectMessageRecord(EventScriptContext *self, u8 *cmd) {
    SaveData_GetSceneLoadParameters()[0x12] = cmd[2];
    return 0x10;
}
