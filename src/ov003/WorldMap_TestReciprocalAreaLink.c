#include "types.h"
#pragma opt_loop_invariants off
typedef struct { u8 pad0; u8 first; u8 last; u8 pad3[5]; } WorldMapAreaNodeRangeAccess;
typedef struct { u8 pad[3]; u8 link; u8 pad2[20]; } WorldMapNodeLinkAccess;
typedef struct { u8 pad[0x13c]; WorldMapAreaNodeRangeAccess *areaNodeRanges; WorldMapNodeLinkAccess *nodeLinks; } WorldMapAreaLinkAccess;
extern WorldMapAreaLinkAccess *gWorldMap;
extern u32 WorldMap_GetNodeSaveFlag4E0(u32 x);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
BOOL WorldMap_TestReciprocalAreaLink(s32 firstAreaIndex, s32 secondAreaIndex) {
    s32 secondAreaId;
    s32 firstAreaId;
    volatile WorldMapAreaNodeRangeAccess *firstAreaRange;
    s32 i;
    firstAreaId = firstAreaIndex + 1;
    secondAreaId = secondAreaIndex + 1;
    firstAreaRange = &gWorldMap->areaNodeRanges[firstAreaId];
    i = firstAreaRange->first;
    goto cond;
body:
    {
        if (WorldMap_GetNodeSaveFlag4E0(i) != 0) {
            WorldMapNodeLinkAccess *nodeLinks = gWorldMap->nodeLinks;
            u32 outgoingAreaId = nodeLinks[i].link;
            if (outgoingAreaId != 0 && outgoingAreaId == secondAreaId) {
                volatile WorldMapAreaNodeRangeAccess *returnAreaRange = &gWorldMap->areaNodeRanges[outgoingAreaId];
                s32 j;
                j = returnAreaRange->first;
                goto cond2;
            body2:
                {
                    u32 returnAreaId = nodeLinks[j].link;
                    if (returnAreaId != 0 && firstAreaId == returnAreaId) return 1;
                }
                j++;
            cond2:
                if (j <= returnAreaRange->last) goto body2;
            }
        }
    }
    i++;
cond:
    if (i <= firstAreaRange->last) goto body;
    return 0;
}
#pragma opt_strength_reduction reset
