#include "event_script_opcode.h"
extern s32 EventScript_MoveMapView(s32, s32, u32, u32);
extern void EventScript_IsMapViewMoveDone(void);
s32 EventScript_OpMoveMapView(EventScriptContext *opcodeContext, u8 *command)
{
    u32 *scriptView = (u32 *)opcodeContext;
    s32 r = EventScript_MoveMapView((s16)(command[2] | (command[3] << 8)), (s16)(command[4] | (command[5] << 8)), command[6], command[7]);
    if (r != 0x10)
        scriptView[7] = (u32)EventScript_IsMapViewMoveDone;
    return r;
}
