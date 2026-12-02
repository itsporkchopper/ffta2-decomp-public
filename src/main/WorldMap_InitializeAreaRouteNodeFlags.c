#include "world_map_data.h"
#pragma opt_strength_reduction off
extern void WorldMap_ResetMenuSelectionsAndResumeStates(void);
extern void SaveData_SetByteVariable(s32 a, s32 value);
extern void CallbackQueue_WaitForVBlanks(s32 requestedVBlankCount);
extern void SaveData_SetFlag(u32 flagIndex, s32 flagValue);
void WorldMap_InitializeAreaRouteNodeFlags(void)
{
    WorldMapNodeDefinition *nodeDefinitions;
    s32 i;
    WorldMap_ResetMenuSelectionsAndResumeStates();
    SaveData_SetByteVariable(0x14, 1);
    SystemData_LoadTable(SYSTEM_DATA_WORLD_MAP_NODE, -1);
w:
    if (SystemData_PollLoads() == 0) {
        CallbackQueue_WaitForVBlanks(1);
        goto w;
    }
    nodeDefinitions = SystemData_GetWorldMapNodeDefinition(0);
    i = 0;
    goto cond;
body:
    SaveData_SetFlag((u16)(i + 0x6a), nodeDefinitions[i].hiddenNode == 0 ? 1 : 0);
    i++;
cond:
    if (i < 0x8a) goto body;
    SystemData_FreeTable(SYSTEM_DATA_WORLD_MAP_NODE);
}
