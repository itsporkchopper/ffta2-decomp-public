#include "world_map_state.h"
extern WorldMapState *gWorldMap;
extern s8 gWorldMapAreaPointIndices[];
extern s32 SaveData_GetByteVariable(u32 variableIndex);
extern s32 WorldMap_TestReciprocalAreaLink(s32 firstAreaIndex, s32 secondAreaIndex);
extern s32 WorldMap_TestWorldRoutePointFlag(s32 worldRoutePointIndex);
extern s32 WorldMap_IsAreaNotInJumpList(s32 areaId);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
void WorldMap_BuildAreaJumpList(void)
{
    WorldMapAreaNodeRange *candidateAreaRange;
    WorldMapAreaNodeRange *currentAreaRange;
    s32 candidateLinkedAreaId;
    s32 i;
    s32 linkedAreaId;
    s32 currentAreaId;
    s32 mode;
    s32 k;
    mode = 0;
    currentAreaId = SaveData_GetByteVariable(0x16);
    gWorldMap->areaSelectionList[0] = currentAreaId;
    gWorldMap->areaSelectionCount = 1;
    gWorldMap->areaSelectionIndex = 0;
    currentAreaRange = &gWorldMap->areaNodeRanges[currentAreaId];
    if (currentAreaRange->jumpGroup0) {
        mode = 0;
    }
    if (currentAreaRange->jumpGroup1) {
        mode = 1;
    }
    if (currentAreaRange->jumpGroup2) {
        mode = 2;
    }
    i = currentAreaRange->firstNodeId;
    goto c1;
b1:
    {
        linkedAreaId = gWorldMap->nodeDefinitions[i].linkedAreaId;
        if (linkedAreaId != 0) {
            if (WorldMap_TestReciprocalAreaLink(gWorldMapAreaPointIndices[currentAreaId], gWorldMapAreaPointIndices[linkedAreaId]) == 1) {
                if (WorldMap_TestWorldRoutePointFlag(gWorldMapAreaPointIndices[linkedAreaId]) != 0) {
                    gWorldMap->areaSelectionList[gWorldMap->areaSelectionCount] = linkedAreaId;
                    gWorldMap->areaSelectionCount++;
                }
            }
        }
    }
    i++;
c1:
    if (i <= currentAreaRange->lastNodeId) goto b1;
    i = 1;
    goto c2;
b2:
    {
        candidateAreaRange = &gWorldMap->areaNodeRanges[i];
        if (i == currentAreaId) {
            goto n2;
        }
        if (mode == 0 && !candidateAreaRange->jumpGroup0) {
            goto n2;
        }
        if (mode == 1 && !candidateAreaRange->jumpGroup1) {
            goto n2;
        }
        if (mode == 2 && !candidateAreaRange->jumpGroup2) {
            goto n2;
        }
        k = candidateAreaRange->firstNodeId;
        goto c3;
b3:
        {
            candidateLinkedAreaId = gWorldMap->nodeDefinitions[k].linkedAreaId;
            if (candidateLinkedAreaId != 0) {
                if (WorldMap_TestReciprocalAreaLink(gWorldMapAreaPointIndices[i], gWorldMapAreaPointIndices[candidateLinkedAreaId]) == 1) {
                    if (WorldMap_TestWorldRoutePointFlag(gWorldMapAreaPointIndices[candidateLinkedAreaId]) != 0) {
                        if (WorldMap_IsAreaNotInJumpList(candidateLinkedAreaId) != 0) {
                            gWorldMap->areaSelectionList[gWorldMap->areaSelectionCount] = candidateLinkedAreaId;
                            gWorldMap->areaSelectionCount++;
                        }
                    }
                }
            }
        }
        k++;
c3:
        if (k <= candidateAreaRange->lastNodeId) goto b3;
    }
n2:
    i++;
c2:
    if (i <= 0x14) goto b2;
    {
        WorldMapState *worldMap = gWorldMap;
        i = 0;
        goto c4;
b4:
        if (worldMap->cursorAreaId == worldMap->areaSelectionList[i]) {
            worldMap->areaSelectionIndex = i;
            return;
        }
        i++;
c4:
        if (i < worldMap->areaSelectionCount) goto b4;
    }
}
