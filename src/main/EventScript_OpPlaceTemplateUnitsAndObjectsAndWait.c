#include "event_script_opcode.h"
extern s32 EventScript_PlaceTemplateUnitsAndObjects(u32);
extern void Battle_AreResourceAndActorQueuesEmpty(void);
s32 EventScript_OpPlaceTemplateUnitsAndObjectsAndWait(EventScriptContext *opcodeContext, u8 *command)
{
    u32 *scriptView = (u32 *)opcodeContext;
    u8 f = 0;
    if (command[2] != 0) f |= 0x40;
    if (EventScript_PlaceTemplateUnitsAndObjects(f) != 0) {
        scriptView[7] = (u32)Battle_AreResourceAndActorQueuesEmpty;
        return 0x15;
    }
    return 0x10;
}
