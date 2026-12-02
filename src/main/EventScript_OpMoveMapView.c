#include "event_script_context.h"
extern s32 EventScript_MoveMapView(s32, s32, u32, u32);
extern s32 EventScript_IsMapViewMoveDone(void);
s32 EventScript_OpMoveMapView(EventScriptContext *opcodeContext, u8 *command)
{
    s32 status = EventScript_MoveMapView((s16)(command[2] | (command[3] << 8)), (s16)(command[4] | (command[5] << 8)), command[6], command[7]);
    if (status != 0x10)
        opcodeContext->waitPredicate = EventScript_IsMapViewMoveDone;
    return status;
}
