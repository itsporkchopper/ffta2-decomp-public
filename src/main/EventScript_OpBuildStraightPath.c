#include "event_script_opcode.h"
extern void EventPath_BuildStraight(u32, u32, u32, u32, u32);
s32 EventScript_OpBuildStraightPath(EventScriptContext *scriptContext, u8 *command)
{
s32 b3 = command[3];
s32 b4 = command[4];
u8 a = command[2];
u8 x = b3 & 0xf;
u8 y = (b3 >> 4) & 0xf;
u8 z = b4 & 0xf;
u8 w = (b4 >> 4) & 0xf;
EventPath_BuildStraight(a, x, y, z, w);
return 0x10;
}
