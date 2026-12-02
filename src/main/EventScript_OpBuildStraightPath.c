#include "event_script_opcode.h"
extern void EventPath_BuildStraight(u32, u32, u32, u32, u32);
s32 EventScript_OpBuildStraightPath(EventScriptContext *scriptContext, u8 *command)
{
s32 packedStartTile = command[3];
s32 packedEndTile = command[4];
u8 pathIndex = command[2];
u8 startX = packedStartTile & 0xf;
u8 startY = (packedStartTile >> 4) & 0xf;
u8 endX = packedEndTile & 0xf;
u8 endY = (packedEndTile >> 4) & 0xf;
EventPath_BuildStraight(pathIndex, startX, startY, endX, endY);
return 0x10;
}
