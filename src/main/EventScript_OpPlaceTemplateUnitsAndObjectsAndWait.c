#include "event_script_context.h"
extern s32 EventScript_PlaceTemplateUnitsAndObjects(u32);
extern s32 Battle_AreResourceAndActorQueuesEmpty(void);
s32 EventScript_OpPlaceTemplateUnitsAndObjectsAndWait(EventScriptContext *opcodeContext, u8 *command)
{
    u8 creationFlags = 0;
    if (command[2] != 0) creationFlags |= 0x40;
    if (EventScript_PlaceTemplateUnitsAndObjects(creationFlags) != 0) {
        opcodeContext->waitPredicate = Battle_AreResourceAndActorQueuesEmpty;
        return 0x15;
    }
    return 0x10;
}
