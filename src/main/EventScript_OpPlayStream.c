#include "event_script_opcode.h"
extern u8 *SaveData_GetSceneLoadParameters(void);
extern void EventAudio_PlayStream(u32, u32);
s32 EventScript_OpPlayStream(EventScriptContext *scriptContext, u8 *command)
{
    u8 *g = SaveData_GetSceneLoadParameters();
    u32 a = command[2];
    u32 b = command[3];
    if (a == 0xff) a = g[0xf];
    EventAudio_PlayStream(a, b);
    return 0x10;
}
