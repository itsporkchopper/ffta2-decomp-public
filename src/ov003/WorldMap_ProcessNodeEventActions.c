#include "types.h"

typedef struct WorldMapNodeActionAccess { u8 pad[0x14]; s32 kind; u8 pad2[0x30 - 0x18]; } WorldMapNodeActionAccess;
typedef struct WorldMapNodeActionContextAccess { u8 pad0[0x8360]; WorldMapNodeActionAccess *nodeEntries; } WorldMapNodeActionContextAccess;
extern WorldMapNodeActionContextAccess *gWorldMap;
extern s32 EventScript_ProcessSceneActionWithStatusChecks(u32 a);
extern void WorldMap_PlaySound(u32 a);
extern u32 WorldMap_ProcessPendingActions(u32 *a, u32 b, s32 c);
extern void WorldMap_SetMenuButtonVisible(u32 a);
extern void WorldMap_UpdateNodeStateEffects(u32 a);
extern s32 WorldMap_AreNodeRemovalTransitionsIdle(void);

u32 WorldMap_ProcessNodeEventActions(u32 *context, s32 nodeIndex, s32 allowActionSound)
{
    s32 queryResult;
    u32 actionResult;
    queryResult = EventScript_ProcessSceneActionWithStatusChecks(8);
    if (queryResult != 0 && allowActionSound != 0) WorldMap_PlaySound(1);
    actionResult = WorldMap_ProcessPendingActions(context, 0xc, queryResult);
    if ((actionResult & 1) != 0) {
        switch (gWorldMap->nodeEntries[nodeIndex].kind) {
        case 5: case 6: case 8: case 0x11: case 0x12: case 0x13: case 0x14:
            WorldMap_SetMenuButtonVisible(0);
            break;
        }
        WorldMap_UpdateNodeStateEffects(0);
        if (WorldMap_AreNodeRemovalTransitionsIdle() == 0) {
            WorldMap_SetMenuButtonVisible(0);
            for (;;) {
                if (WorldMap_AreNodeRemovalTransitionsIdle() != 0) {
                    switch (gWorldMap->nodeEntries[nodeIndex].kind) {
                    case 5: case 6: case 8: case 0x11: case 0x12: case 0x13: case 0x14:
                        break;
                    default:
                        WorldMap_SetMenuButtonVisible(1);
                        break;
                    }
                    break;
                }
                WorldMap_UpdateNodeStateEffects(0);
                ((void (*)(u32))context[3])(1);
            }
        }
    }
    return actionResult;
}
