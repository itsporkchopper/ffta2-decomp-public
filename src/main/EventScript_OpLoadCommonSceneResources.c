#include "event_script_opcode.h"
extern s32 Scene_RequestCommonResources(void);
extern s32 Scene_GetSubmode(void);
s32 EventScript_OpLoadCommonSceneResources(EventScriptContext *scriptContext, u8 *command)
{
    if (Scene_RequestCommonResources() == 0) return 0x10;
    if (Scene_GetSubmode() == 8) return 0x20;
    return 0x1f;
}
