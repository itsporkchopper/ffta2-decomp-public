#include "world_map_state.h"
typedef struct { s32 p0; s32 x; s32 y; s32 p3; s32 p4; s32 effectChoice; s32 pad[6]; } WorldMapAreaNodeRuntimeView;
extern WorldMapState *gWorldMap;
extern u32 WorldMap_TestAreaRouteNodeFlag(s32 areaRouteNodeIndex);
extern BOOL WorldMap_IsCursorCycleNodeKind(s32 effectChoice);
extern void WorldMap_ClampAreaCursor(s32 *cursorWords);

#define G gWorldMap

#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_dead_assignments off
s32 WorldMap_UpdateAreaCursor(u16 heldKeys, u16 repeatedKeys, u16 *pressedKeys, s32 areaNodeIndexOffset, s32 *cursorAtNodeOut, s32 currentNodeIndex) {
    s32 cursorMoved;
    s32 i;
    s32 cycleNodeIndex;
    s32 nearestDistanceSquared = 0x7fffffff;
    s32 nearestNodeIndex;
    s32 *cursorWords = *(s32 **)((u8 *)G + 0x1bc);
    {
    s32 cursorX = cursorWords[1] / 4096;
    s32 cursorY = cursorWords[2] / 4096;
    nearestNodeIndex = -1;
    i = 0;
    goto lc;
lb:
    if (WorldMap_TestAreaRouteNodeFlag((s32)((u32)areaNodeIndexOffset + (u32)i)) != 0) {
        WorldMapAreaNodeRuntimeView *node = (WorldMapAreaNodeRuntimeView *)&G->nodeEntries[i];
        s32 deltaX = (s32)((u32)cursorX - (u32)node->x);
        s32 deltaY = (s32)((u32)cursorY - (u32)node->y);
        s32 distanceSquared = deltaX * deltaX + deltaY * deltaY;
        if (distanceSquared < nearestDistanceSquared && distanceSquared < 400) {
            nearestNodeIndex = i;
            nearestDistanceSquared = distanceSquared;
        }
    }
    i++;
lc:
    if (i < G->nodeCount) goto lb;
    }
    if ((repeatedKeys & 0x300) != 0 || (*pressedKeys & 2) != 0) {
        cursorMoved = 0;
        if ((*pressedKeys & 2) != 0) {
            cursorMoved = 1;
            G->cursorNodeIndex = currentNodeIndex;
            *(volatile u16 *)pressedKeys = 0;
            goto done;
        } else if ((repeatedKeys & 0x100) != 0) {
            cycleNodeIndex = G->cursorNodeIndex;
            for (;;) {
                cycleNodeIndex++;
                if (cycleNodeIndex >= G->nodeCount) cycleNodeIndex = 0;
                if (G->cursorNodeIndex == cycleNodeIndex) break;
                if (WorldMap_IsCursorCycleNodeKind(G->nodeEntries[cycleNodeIndex].effectChoice) != 0 && WorldMap_TestAreaRouteNodeFlag((s32)((u32)areaNodeIndexOffset + (u32)cycleNodeIndex)) != 0) {
                    cursorMoved = 1;
                    break;
                }
            }
            G->cursorNodeIndex = cycleNodeIndex;
        } else if ((repeatedKeys & 0x200) != 0) {
            cycleNodeIndex = G->cursorNodeIndex;
            for (;;) {
                cycleNodeIndex--;
                if (cycleNodeIndex < 0) cycleNodeIndex = (s16)((u32)G->nodeCount - 1u);
                if (G->cursorNodeIndex == cycleNodeIndex) break;
                if (WorldMap_IsCursorCycleNodeKind(G->nodeEntries[cycleNodeIndex].effectChoice) != 0 && WorldMap_TestAreaRouteNodeFlag((s32)((u32)areaNodeIndexOffset + (u32)cycleNodeIndex)) != 0) {
                    cursorMoved = 1;
                    break;
                }
            }
            G->cursorNodeIndex = cycleNodeIndex;
        } else {
            goto done;
        }
        i = cycleNodeIndex;
    done:
        if (cursorMoved == 0) return -1;
        if ((heldKeys & 0xf0) != 0) *cursorAtNodeOut = 1;
        {
            s32 newCursorNodeIndex = G->cursorNodeIndex;
            cursorWords[1] = (s32)((u32)G->nodeEntries[newCursorNodeIndex].x << 12);
            cursorWords[2] = (s32)((u32)G->nodeEntries[newCursorNodeIndex].y << 12);
            G->hoveredNodeIndex = newCursorNodeIndex;
            G->infoNodeIndex = newCursorNodeIndex;
        }
        return 1;
    } else {
        s32 reached;
        cursorMoved = 0;
        if ((heldKeys & 0x40) != 0) {
            cursorMoved = 1;
            cursorWords[2] = (s32)((u32)cursorWords[2] - 0x3000u);
        } else if ((heldKeys & 0x80) != 0) {
            cursorWords[2] = (s32)((u32)cursorWords[2] + 0x3000u);
            cursorMoved = 1;
        }
        if ((heldKeys & 0x10) != 0) {
            cursorMoved = 1;
            cursorWords[1] = (s32)((u32)cursorWords[1] + 0x3000u);
        } else if ((heldKeys & 0x20) != 0) {
            cursorMoved = 1;
            cursorWords[1] = (s32)((u32)cursorWords[1] - 0x3000u);
        }
        if (nearestNodeIndex != -1) {
            if (nearestDistanceSquared < 100) G->infoNodeIndex = nearestNodeIndex;
        } else {
            G->infoNodeIndex = nearestNodeIndex;
        }
        if (nearestNodeIndex == -1) {
            G->cursorAttractionFactorFx12 = 0;
            G->hoveredNodeIndex = -1;
        } else {
            if (G->hoveredNodeIndex != nearestNodeIndex) {
            if (nearestDistanceSquared <= 4) {
                WorldMapAreaNodeRuntimeView *snapNode = (WorldMapAreaNodeRuntimeView *)&G->nodeEntries[nearestNodeIndex];
                s32 snapX = snapNode->x << 12;
                s32 snapY = snapNode->y;
                cursorWords[1] = snapX;
                cursorWords[2] = snapY << 12;
                G->cursorAttractionFactorFx12 = 0;
                G->cursorNodeIndex = nearestNodeIndex;
                G->hoveredNodeIndex = nearestNodeIndex;
            } else if (nearestDistanceSquared < 400) {
                WorldMapAreaNodeRuntimeView *attractNode = (WorldMapAreaNodeRuntimeView *)&G->nodeEntries[nearestNodeIndex];
                s32 targetNodeX = attractNode->x;
                s32 targetXFx12 = (s32)((u32)targetNodeX << 12);
                s32 targetNodeY = attractNode->y;
                s32 deltaXFx12 = (s32)(((u32)(s32)((u32)targetNodeX << 12)) - (u32)cursorWords[1]);
                s32 deltaYFx12 = ((s32)((u32)targetNodeY << 12)) - cursorWords[2];
                s32 deltaXPixels = deltaXFx12 / 4096;
                if (deltaXPixels == 0) {
                    cursorWords[1] = targetXFx12;
                } else {
                    cursorWords[1] += deltaXFx12 * G->cursorAttractionFactorFx12 / 4096;
                    if (deltaXFx12 < 0) {
                        if (cursorWords[1] <= targetXFx12) cursorWords[1] = targetXFx12;
                    } else {
                        if (cursorWords[1] >= targetXFx12) cursorWords[1] = targetXFx12;
                    }
                }
                if (deltaYFx12 / 4096 == 0) {
                    cursorWords[2] = ((s32)((u32)targetNodeY << 12));
                } else {
                    s32 previousCursorYFx12 = cursorWords[2];
                    cursorWords[2] = (s32)((u32)previousCursorYFx12 + (u32)((s32)((u32)deltaYFx12 * (u32)G->cursorAttractionFactorFx12) / 4096));
                    if (deltaYFx12 < 0) {
                        if (cursorWords[2] <= ((s32)((u32)targetNodeY << 12))) cursorWords[2] = ((s32)((u32)targetNodeY << 12));
                    } else {
                        if (cursorWords[2] >= ((s32)((u32)targetNodeY << 12))) cursorWords[2] = ((s32)((u32)targetNodeY << 12));
                    }
                }
                if (cursorMoved == 0) {
                    G->cursorAttractionFactorFx12 = (s32)((u32)G->cursorAttractionFactorFx12 + 0x88u);
                } else {
                    G->cursorAttractionFactorFx12 = (s32)((u32)G->cursorAttractionFactorFx12 - 0x88u);
                    if (G->cursorAttractionFactorFx12 < 0) G->cursorAttractionFactorFx12 = 0;
                }
            } else {
                G->hoveredNodeIndex = -1;
            }
            } else {
                if (nearestDistanceSquared < 400 && (heldKeys & 0xf0) == 0) G->hoveredNodeIndex = -1;
            }
        }
        WorldMap_ClampAreaCursor(cursorWords);
        reached = 0;
        if (nearestNodeIndex != -1) {
            if (G->nodeEntries[nearestNodeIndex].x == cursorWords[1] / 4096 && G->nodeEntries[nearestNodeIndex].y == cursorWords[2] / 4096) reached = 1;
        }
        *cursorAtNodeOut = reached;
        if ((heldKeys & 0xf0) == 0 && reached != 0) return 1;
        return -1;
    }
}
