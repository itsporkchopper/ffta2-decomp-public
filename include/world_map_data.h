#ifndef FFTA2_WORLD_MAP_DATA_H
#define FFTA2_WORLD_MAP_DATA_H

#include "system_data.h"

/* World map records (tables 8, 9).
 * Field evidence: docs/formats/system-data.md. */

/* Table 8: 21 x 8 bytes, one per world map area (WorldMap_HandleMapViewMessage.c:117 loops i < 0x15). */
typedef struct WorldMapAreaNodeRange {
    u8 unk_00;             /* 0x00 */
    u8 firstNodeId;        /* 0x01 table 9 index: WorldMap_BuildAreaJumpList.c:36, MenuWidget_FindEntryMessageOffset.c:17 */
    u8 lastNodeId;         /* 0x02 inclusive: WorldMap_BuildAreaJumpList.c:52, MenuWidget_FindEntryMessageOffset.c:17 */
    u8 efxChancePercent;   /* 0x03 0 = never; else Rand_NextU32(0) % 101 <= x: WorldMap_UpdateAreaEfxChoiceCache.c:15 */
    u8 efxChoice;          /* 0x04 WorldMapState.areaEfxChoice when the roll passes: WorldMap_UpdateAreaEfxChoiceCache.c:16 */
    u8 jumpGroup0 : 1;     /* 0x05 bit0: the area jump list mode 0 group, WorldMap_BuildAreaJumpList.c:27,61 */
    u8 jumpGroup1 : 1;     /*      bit1: mode 1, WorldMap_BuildAreaJumpList.c:30,64 */
    u8 jumpGroup2 : 1;     /*      bit2: mode 2, WorldMap_BuildAreaJumpList.c:33,67 */
    u8 unk_05 : 5;         /*      bits 3-7 */
    u8 unk_06[2];          /* 0x06 */
} WorldMapAreaNodeRange;
SYSTEM_DATA_ASSERT_SIZE(WorldMapAreaNodeRange, 8);

/*
 * Table 9: 138 x 24 bytes, one per world map node (i < 0x8a,
 * WorldMap_InitializeAreaRouteNodeFlags.c:23-26). Bytes 0x04-0x11 choose
 * the node's effect: WorldMap_LoadAreaMap.c:191-215 starts from
 * baseEffectChoice and lets each conditional choice override it when its
 * event threshold (<= EventScript saved state) or its byte variable
 * (variable == value) holds.
 */
typedef struct WorldMapNodeDefinition {
    u8 unk_00[3];          /* 0x00 */
    u8 linkedAreaId;       /* 0x03 0 = none: WorldMap_BuildAreaJumpList.c:40, WorldMap_TestReciprocalAreaLink.c:21, */
                           /*      WorldMap_IsRouteEdgePassable.c:16 */
    u8 baseEffectChoice;   /* 0x04 WorldMap_LoadAreaMap.c:191 */
    u8 unk_05;             /* 0x05 */
    u16 firstOverrideEventThreshold;  /* 0x06 WorldMap_LoadAreaMap.c:193-194 */
    u16 firstOverrideVariableIndex;   /* 0x08 WorldMap_LoadAreaMap.c:198-199 */
    u8 firstOverrideVariableValue;    /* 0x0a WorldMap_LoadAreaMap.c:199 */
    u8 firstConditionalEffectChoice;  /* 0x0b 0 = none: WorldMap_LoadAreaMap.c:192,195 */
    u16 secondOverrideEventThreshold; /* 0x0c WorldMap_LoadAreaMap.c:205-206 */
    u16 secondOverrideVariableIndex;  /* 0x0e WorldMap_LoadAreaMap.c:210-211 */
    u8 secondOverrideVariableValue;   /* 0x10 WorldMap_LoadAreaMap.c:211 */
    u8 secondConditionalEffectChoice; /* 0x11 0 = none: WorldMap_LoadAreaMap.c:204,207 */
    u8 hiddenNode;         /* 0x12 0: flag 0x6a + node set at start (WorldMap_InitializeAreaRouteNodeFlags.c:23); */
                           /*      nonzero: its kakusi image is drawn once that flag is set (WorldMap_BlitNodeImages.c:23) */
    u8 unk_13[5];          /* 0x13 */
} WorldMapNodeDefinition;
SYSTEM_DATA_ASSERT_SIZE(WorldMapNodeDefinition, 24);

WorldMapAreaNodeRange *SystemData_GetWorldMapAreaNodeRange(s32 idx);
WorldMapNodeDefinition *SystemData_GetWorldMapNodeDefinition(s32 idx);

#endif
