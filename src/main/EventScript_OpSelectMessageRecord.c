#include "event_script_opcode.h"
#include "save_data.h"
extern SaveSceneLoadParameters *SaveData_GetSceneLoadParameters(void);
s32 EventScript_OpSelectMessageRecord(EventScriptContext *scriptContext, u8 *command) {
    SaveData_GetSceneLoadParameters()->selectedMessageRecordIndex = command[2];
    return 0x10;
}
