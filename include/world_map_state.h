#ifndef FFTA2_WORLD_MAP_STATE_H
#define FFTA2_WORLD_MAP_STATE_H

#include "system_data.h"
#include "world_map_data.h"

/*
 * World map state (ov003): one heap block of 0x8dc4 bytes that
 * WorldMap_Init allocates and zero-fills into gWorldMap (0x0213f0a0, bss;
 * WorldMap_Init.c:121-122); WorldMap_Exit clears the pointer
 * (WorldMap_Exit.c:98).
 *
 * Regions whose size the code proves, in order:
 *   +0x02e0 effect slots      32 x 0x58  WorldMap_AllocateEffectSlot.c:10-25
 *   +0x0de0 route search stack 0x2000    Thread_CallWithTemporaryStack, WorldMap_FindRoute.c:48
 *   +0x2de0 route search pool  0x200 x 0x28 nodes + 4 words, WorldMap_SearchShortestRoute.c:20-35
 *   +0x88b4 choice list data   0x510     cleared WorldMapMenus.c:45,60; ends the block
 * The area-view code once reached +0x8360..+0x887c through a gWorldMap +
 * 0x8000 view; plain field accesses compile to the same base + 0x8000 code
 * (WorldMap_EnterAreaView.c:66-68, WorldMap_ExitAreaView.c:116-120 MATCH).
 *
 * Fields carry the file:line of a reader or writer; unk_ fields are bytes
 * no ov003 source names. The gWorldMap extern stays in each source.
 */

#define WORLD_MAP_STATE_SIZE 0x8dc4
#define WORLD_MAP_EFFECT_SLOT_SIZE 0x58
#define WORLD_MAP_EFFECT_SLOT_COUNT 0x20
#define WORLD_MAP_NODE_ENTRY_SIZE 0x30
#define WORLD_MAP_ROUTE_SEARCH_NODE_SIZE 0x28
#define WORLD_MAP_ROUTE_SEARCH_NODE_COUNT 0x200
#define WORLD_MAP_ROUTE_SEARCH_STACK_SIZE 0x2000
#define WORLD_MAP_AREA_COUNT 21
#define WORLD_MAP_CHOICE_LIST_SIZE 0x510

/*
 * An effect slot (0x58): WorldMap_AllocateEffectSlot claims a free one
 * (active == 0) and sets 0x4c, 0x0c, 0x50 and 0x54 (WorldMap_AllocateEffectSlot.c:15-20).
 */
typedef struct WorldMapEffectSlot {
    s16 active;                     /* 0x00 WorldMap_AllocateEffectSlot.c:15-16 */
    s16 transformMode;              /* 0x02 WorldMap_LoadAreaMap.c:240, WorldMap_EnterAreaView.c:135 */
    s32 positionX;                  /* 0x04 fx12: WorldMap_LoadAreaMap.c:241 */
    s32 positionY;                  /* 0x08 fx12: WorldMap_LoadAreaMap.c:242 */
    s32 verticalOffset;             /* 0x0c WorldMap_AllocateEffectSlot.c:18, WorldMap_EnterAreaView.c:134 */
    s32 effectHandle;               /* 0x10 WorldMap_LoadAreaMap.c:246, WorldMap_UpdateNodeStateEffect.c:121 */
    s32 transformMatrix[12];        /* 0x14 4x3 fx32 matrix passed to EfxCommon_CreateInstanceHandleThunk: */
                                    /*      WorldMap_LoadAreaMap.c:246 */
    s32 scale;                      /* 0x44 fx12: WorldMap_LoadAreaMap.c:239, WorldMap_EnterAreaView.c:83 */
    s32 depth;                      /* 0x48 WorldMap_LoadAreaMap.c:244,336 */
    s32 spriteAlphaMultiplier;      /* 0x4c 0x1f = opaque: WorldMap_AllocateEffectSlot.c:17, WorldMap_EnterAreaView.c:81 */
    s32 playbackAndDrawingEnabled;  /* 0x50 WorldMap_AllocateEffectSlot.c:19, WorldMapMenus.c:308,344 */
    s32 horizontalScaleMultiplier;  /* 0x54 1 or -1: WorldMap_AllocateEffectSlot.c:20 */
} WorldMapEffectSlot;
SYSTEM_DATA_ASSERT_SIZE(WorldMapEffectSlot, WORLD_MAP_EFFECT_SLOT_SIZE);

/* A node of the loaded area (0x30): nodeCount of them, WorldMap_LoadAreaMap.c:184-185. */
typedef struct WorldMapNodeEntry {
    s16 hasEffect;                  /* 0x00 1 when the node got an effect slot: WorldMap_LoadAreaMap.c:249,259 */
    s16 removalState;               /* 0x02 WorldMap_UpdateNodeStateEffect.c:118,135, WorldMap_AreNodeRemovalTransitionsIdle.c:13 */
    s32 x;                          /* 0x04 map pixels: WorldMap_ResetNodeEntryPositions.c:19,24 */
    s32 y;                          /* 0x08 WorldMap_ResetNodeEntryPositions.c:21-25 */
    s32 baseMapX;                   /* 0x0c WorldMap_LoadAreaMap.c:251, WorldMap_ResetNodeEntryPositions.c:19 */
    s32 baseMapY;                   /* 0x10 WorldMap_LoadAreaMap.c:252, WorldMap_ResetNodeEntryPositions.c:21 */
    s32 effectChoice;               /* 0x14 WorldMap_LoadAreaMap.c:271, WorldMap_RunAreaMap.c:233 */
    s32 nodeIndex;                  /* 0x18 global node id (table 9 index): WorldMap_LoadAreaMap.c:272 */
    s8 unk_1c;                      /* 0x1c 1 with an effect slot, else 0: WorldMap_LoadAreaMap.c:253,263 */
    s8 stateEffectCountdown;        /* 0x1d WorldMap_LoadAreaMap.c:254,264 */
    s8 stateEffectPhase;            /* 0x1e WorldMap_LoadAreaMap.c:255,265 */
    s8 stateEffectCountdownEnabled; /* 0x1f WorldMap_LoadAreaMap.c:273, WorldMap_UpdateNodeStateEffect.c:66 */
    WorldMapEffectSlot *effectSlot; /* 0x20 WorldMap_LoadAreaMap.c:256,335 */
    s32 depth;                      /* 0x24 from gWorldMapNodeDepthStorage: WorldMap_LoadAreaMap.c:334, */
                                    /*      WorldMap_EnterAreaView.c:66, WorldMap_TravelAreaRoute.c:120 */
    s32 unk_28;                     /* 0x28 WorldMap_LoadAreaMap.c:333 */
    s32 effectDepth;                /* 0x2c copied to the effect slot's depth: WorldMap_LoadAreaMap.c:332,336 */
} WorldMapNodeEntry;
SYSTEM_DATA_ASSERT_SIZE(WorldMapNodeEntry, WORLD_MAP_NODE_ENTRY_SIZE);

/* A route edge of the ship line data (8 bytes): WorldMap_FindRoute.c:13. */
typedef struct WorldMapRouteEdge {
    s16 endpointA;                  /* 0x00 world point index: WorldMap_FindRoute.c:18 */
    s16 endpointB;                  /* 0x02 WorldMap_FindRoute.c:18 */
    u8 unk_04[4];                   /* 0x04 */
} WorldMapRouteEdge;
SYSTEM_DATA_ASSERT_SIZE(WorldMapRouteEdge, 8);

/* A route search tree node (0x28): the root is set up at WorldMap_SearchShortestRoute.c:23-35. */
typedef struct WorldMapRouteSearchNode {
    s16 edgeIndex;                  /* 0x00 WorldMap_SearchShortestRoute.c:122 */
    u8 firstStepPointId;            /* 0x02 0xff at the root: WorldMap_SearchShortestRoute.c:26 */
    u8 destinationReached;          /* 0x03 WorldMap_SearchShortestRoute.c:25, WorldMap_SelectShortestRoute.c:29 */
    struct WorldMapRouteSearchNode *children[8]; /* 0x04 WorldMap_SearchShortestRoute.c:122 */
    struct WorldMapRouteSearchNode *parent; /* 0x24 WorldMap_SearchShortestRoute.c:24 */
} WorldMapRouteSearchNode;
SYSTEM_DATA_ASSERT_SIZE(WorldMapRouteSearchNode, WORLD_MAP_ROUTE_SEARCH_NODE_SIZE);

/* +0x2de0: WorldMap_SearchShortestRoute.c:20-35, WorldMap_BuildRouteTree.c:41. */
typedef struct WorldMapRouteSearchPool {
    WorldMapRouteSearchNode nodes[WORLD_MAP_ROUTE_SEARCH_NODE_COUNT]; /* 0x0000 */
    WorldMapRouteSearchNode *root;  /* 0x5000 WorldMap_SearchShortestRoute.c:23 */
    s32 allocatedNodeCount;         /* 0x5004 WorldMap_SearchShortestRoute.c:35 */
    WorldMapRouteEdge *edges;       /* 0x5008 state +0x7de8: WorldMap_FindRoute.c:46 */
    s32 edgeCount;                  /* 0x500c state +0x7dec: WorldMap_FindRoute.c:47 */
} WorldMapRouteSearchPool;
SYSTEM_DATA_ASSERT_SIZE(WorldMapRouteSearchPool, 0x5010);

/* An area's element rectangle (8 bytes), one per area: WorldMap_HandleMapViewMessage.c:65-68. */
typedef struct WorldMapAreaRect {
    s16 x;                          /* 0x00 WorldMap_ExitAreaView.c:109 */
    s16 y;                          /* 0x02 WorldMap_ExitAreaView.c:110 */
    s16 width;                      /* 0x04 WorldMap_HandleMapViewMessage.c:67; read signed (ldrsh) WorldMap_GetScrollBounds.c:31 */
    s16 height;                     /* 0x06 WorldMap_HandleMapViewMessage.c:68; read signed (ldrsh) WorldMap_GetScrollBounds.c:37 */
} WorldMapAreaRect;
SYSTEM_DATA_ASSERT_SIZE(WorldMapAreaRect, 8);

/* A world point (4 bytes): worldPointData holds them from +8 (WorldMap_EnterAreaView.c:48, WorldMap_Init.c:240). */
typedef struct WorldMapPoint {
    s16 x;                          /* 0x00 map pixels: WorldMap_EnterAreaView.c:51,55, WorldMap_Init.c:242 */
    s16 y;                          /* 0x02 WorldMap_EnterAreaView.c:52,56, WorldMap_Init.c:245 */
} WorldMapPoint;
SYSTEM_DATA_ASSERT_SIZE(WorldMapPoint, 4);

typedef struct WorldMapState {
    u16 paletteBlendColors[0x60];   /* 0x0000 three 0x20-colour blends: WorldMap_EnterAreaView.c:116-121 */
    u16 *selectPaletteData;         /* 0x00c0 WorldMap_Init.c:189, WorldMap_EnterAreaView.c:117 */
    u16 *normalPaletteData;         /* 0x00c4 WorldMap_Init.c:190, WorldMap_EnterAreaView.c:116 */
    u16 *locaPaletteData;           /* 0x00c8 WorldMap_Init.c:191, WorldMap_EnterAreaView.c:116 */
    u16 *worldBackPaletteData;      /* 0x00cc WorldMap_Init.c:192, WorldMap_EnterAreaView.c:118 */
    u16 *worldBack2PaletteData;     /* 0x00d0 WorldMap_Init.c:193, WorldMap_EnterAreaView.c:118 */
    void *worldMiniData;            /* 0x00d4 area lookup map: WorldMap_Init.c:194, WorldMap_GetAreaAt.c */
    u8 *worldPointData;             /* 0x00d8 points start at +8: WorldMap_Init.c:195, WorldMap_EnterAreaView.c:48 */
    void *areaMapData;              /* 0x00dc */
    void *nodeGraRecords;           /* 0x00e0 */
    void *shipLineData;             /* 0x00e4 route header and edges: WorldMap_Init.c:198,200 */
    u32 airLineTexture;             /* 0x00e8 WorldMap_Init.c:233-234 */
    s32 scrollX;                    /* 0x00ec fx12: WorldMap_ClampScrollOffset.c:10-13, WorldMap_StepScrollOffset.c:8-17 */
    s32 scrollY;                    /* 0x00f0 fx12: WorldMap_ClampScrollOffset.c:15-18, WorldMap_StepScrollOffset.c:23-32 */
    s32 maxScrollX;                 /* 0x00f4 WorldMap_GetScrollBounds.c:50, WorldMap_HandleMapViewMessage.c:59 */
    s32 maxScrollY;                 /* 0x00f8 WorldMap_GetScrollBounds.c:56, WorldMap_HandleMapViewMessage.c:60 */
    u8 selectedPaletteSlot;         /* 0x00fc WorldMap_Init.c:215, WorldMap_HandleMapViewMessage.c:152 */
    u8 normalPaletteSlot;           /* 0x00fd WorldMap_Init.c:216, WorldMap_HandleMapViewMessage.c:152 */
    u8 locaPaletteSlot;             /* 0x00fe WorldMap_Init.c:217 */
    u8 mapUnderPaletteSlot;         /* 0x00ff WorldMap_Init.c:218, WorldMap_HandleMapViewMessage.c:106 */
    s16 cursorAreaId;               /* 0x0100 WorldMap_Init.c:161, WorldMap_UpdateCursorArea.c:9 */
    s16 viewAreaId;                 /* 0x0102 WorldMap_Init.c:162, WorldMap_UpdateCursorArea.c:10 */
    s16 cachedAreaId;               /* 0x0104 -1 = none: WorldMap_UpdateCursorAreaInfo.c:29-33, WorldMapMenus.c:342 */
    s16 cursorNodeIndex;            /* 0x0106 WorldMap_UpdateAreaCursor.c:45-65, WorldMap_RunAreaMap.c:146 */
    s16 infoNodeIndex;              /* 0x0108 WorldMap_UpdateAreaCursor.c:84,105-107, WorldMap_UpdateNodeInfoPanel.c:18 */
    s16 cachedInfoNodeIndex;        /* 0x010a -1 = none: WorldMap_UpdateNodeInfoPanel.c:19,33,85, WorldMapMenus.c:276 */
    s16 hoveredNodeIndex;           /* 0x010c WorldMap_UpdateAreaCursor.c:83,111-113 */
    u8 unk_10e[2];                  /* 0x010e */
    float zoom;                     /* 0x0110 1.0 at WorldMap_Init.c:163; WorldMap_EnterAreaView.c:77 */
    float areaTextureScale;         /* 0x0114 WorldMap_EnterAreaView.c:76; read as bits WorldMap_HandleAreaTextureMessage.c:26 */
    s32 areaTranslationX;           /* 0x0118 fx12: WorldMap_EnterAreaView.c:74, WorldMap_ClampAreaCursor.c:4 */
    s32 areaTranslationY;           /* 0x011c fx12: WorldMap_EnterAreaView.c:75, WorldMap_ClampAreaCursor.c:5 */
    s32 areaPivotDeltaX;            /* 0x0120 WorldMap_EnterAreaView.c:53, WorldMap_HandleAreaTextureMessage.c:24 */
    s32 areaPivotDeltaY;            /* 0x0124 WorldMap_EnterAreaView.c:54, WorldMap_HandleAreaTextureMessage.c:23 */
    s32 zoomPivotX;                 /* 0x0128 fx12: WorldMap_EnterAreaView.c:51, WorldMap_UpdateEffectTransformsAndTextPosition.c:54 */
    s32 zoomPivotY;                 /* 0x012c fx12: WorldMap_EnterAreaView.c:52, WorldMap_UpdateEffectTransformsAndTextPosition.c:55 */
    s32 areaScalePivotX;            /* 0x0130 WorldMap_EnterAreaView.c:84, WorldMap_UpdateEffectTransformsAndTextPosition.c:70 */
    s32 areaScalePivotY;            /* 0x0134 WorldMap_EnterAreaView.c:85, WorldMap_UpdateEffectTransformsAndTextPosition.c:71 */
    s32 areaScale;                  /* 0x0138 fx12: WorldMap_EnterAreaView.c:86, WorldMap_ExitAreaView.c:65 */
    WorldMapAreaNodeRange *areaNodeRanges; /* 0x013c table 8: WorldMap_Init.c:261, WorldMap_UpdateAreaEfxChoiceCache.c:14 */
    WorldMapNodeDefinition *nodeDefinitions; /* 0x0140 table 9: WorldMap_Init.c:262, WorldMap_LoadAreaMap.c:190 */
    u8 *mapViewWindow;              /* 0x0144 WorldMap_Init.c:263,274 */
    u8 *areaTextureWindow;          /* 0x0148 WorldMap_Init.c:264,275 */
    u8 *layoutBWindow;              /* 0x014c WorldMap_HandleLayoutBMessage: WorldMap_Init.c:266,276 */
    u8 *layoutCWindow;              /* 0x0150 WorldMap_HandleAreaViewLayoutCMessage: WorldMap_Init.c:267,277 */
    u8 *layoutDWindow;              /* 0x0154 WorldMap_HandleAreaViewLayoutDMessage: WorldMap_Init.c:268,278 */
    u8 *layoutEWindow;              /* 0x0158 WorldMap_HandleAreaViewLayoutEMessage: WorldMap_Init.c:269,279 */
    u8 *layoutFWindow;              /* 0x015c WorldMap_HandleAreaViewLayoutFMessage: WorldMap_Init.c:270,280 */
    u8 *areaLabelWindow;            /* 0x0160 WorldMap_EnterAreaView.c:44-45 */
    u8 *nodeInfoPanel;              /* 0x0164 WorldMap_Init.c:271, WorldMap_UpdateNodeInfoPanel.c:51, WorldMapMenus.c:267 */
    u8 *areaInfoPanel;              /* 0x0168 WorldMap_Init.c:272, WorldMapMenus.c:243,253 */
    u8 *areaViewOverlayWindow;      /* 0x016c WorldMap_Init.c:265,283 */
    u8 *airLineWindow;              /* 0x0170 WorldMap_Init.c:250-251 */
    u8 *menuButton;                 /* 0x0174 hit rects at +0x7c: WorldMap_Init.c:273, WorldMapMenus.c:237-238 */
    u32 worldGraTexture;            /* 0x0178 WorldMap_Init.c:154, WorldMap_EnterAreaView.c:119 */
    u32 worldWinTexture;            /* 0x017c WorldMap_Init.c:155 */
    u32 weatherWinTexture;          /* 0x0180 WorldMap_Init.c:156 */
    u32 mapUnderTexture;            /* 0x0184 WorldMap_Init.c:153, WorldMap_EnterAreaView.c:121 */
    u32 areaWeatherTexture;         /* 0x0188 WorldMap_Init.c:157 */
    u32 worldGraLayoutResource;     /* 0x018c WorldMap_Init.c:158, WorldMap_HandleAreaLabelMessage.c:24 */
    void *sceneUiUpdateTask;        /* 0x0190 WorldMap_Init.c:128 */
    void *sceneUiDrawTask;          /* 0x0194 WorldMap_Init.c:129 */
    void *deferredTransferFreeTask; /* 0x0198 WorldMap_Init.c:130 */
    void *sceneProjectionSetupTask; /* 0x019c WorldMap_Init.c:131 */
    void *effectUpdateTask;         /* 0x01a0 WorldMap_Init.c:132 */
    void *rootTreeUpdateTask;       /* 0x01a4 WorldMap_Init.c:133 */
    void *rootTreeRenderTask;       /* 0x01a8 WorldMap_Init.c:134 */
    void *graphicsSubmitTask;       /* 0x01ac WorldMap_Init.c:135 */
    u8 unk_1b0[8];                  /* 0x01b0 */
    u32 musicChangeTask;            /* 0x01b8 0 when done: WorldMap_StartMusicChange.c:8, WorldMap_ChangeMusicTask.c:11, */
                                    /*        WorldMap_IsMusicChangeComplete.c:5 */
    WorldMapEffectSlot *cursorEffectSlot; /* 0x01bc WorldMap_UpdateCursorArea.c:6, WorldMap_EnterAreaView.c:134 */
    WorldMapEffectSlot *markerEffectSlot; /* 0x01c0 WorldMap_EnterAreaView.c:81, WorldMap_RunAreaMap.c:160 */
    WorldMapEffectSlot *areaEffectSlots[16]; /* 0x01c4 WorldMap_LoadAreaMap.c:238, WorldMap_EnterAreaView.c:63,91; */
                                    /*        length = gap to the next field */
    WorldMapEffectSlot *nodeStateEffectSlots[16]; /* 0x0204 WorldMap_UpdateNodeStateEffect.c:121,144, WorldMap_EnterAreaView.c:96 */
    s8 cachedNodeStates[16];        /* 0x0244 WorldMap_UpdateNodeStateEffect.c:108,115, WorldMap_ReleaseNodeStateEffect.c:14 */
    WorldMapEffectSlot *listedEffectSlots[32]; /* 0x0254 WorldMap_ReleaseListedEffects.c:12-13, WorldMap_EnterAreaView.c:109 */
    s32 listedEffectCount;          /* 0x02d4 WorldMap_CreateEffectList.c:34,43-44, WorldMap_ReleaseListedEffects.c:16-17 */
    s32 requestedMarkerSequence;    /* 0x02d8 WorldMap_Init.c:312, WorldMap_FaceMarkerTowardCursor.c:14 */
    s32 cachedMarkerSequence;       /* 0x02dc WorldMap_Init.c:313, WorldMap_UpdateEffectTransformsAndTextPosition.c:38-39 */
    WorldMapEffectSlot effectSlots[WORLD_MAP_EFFECT_SLOT_COUNT]; /* 0x02e0 WorldMap_AllocateEffectSlot.c:10-25 */
    u8 routeSearchStack[WORLD_MAP_ROUTE_SEARCH_STACK_SIZE]; /* 0x0de0 temporary stack for WorldMap_SearchShortestRoute: */
                                    /*        WorldMap_FindRoute.c:48 */
    WorldMapRouteSearchPool routeSearch; /* 0x2de0 WorldMap_SearchShortestRoute.c:20, WorldMap_BuildRouteTree.c:41 */
    s32 selectedRouteEdgeCount;     /* 0x7df0 0xffff = no route: WorldMap_FindRoute.c:45,50,53, */
                                    /*        WorldMap_SelectShortestRoute.c:6, WorldMap_TravelAreaRoute.c:139 */
    s32 routeSearchDepth;           /* 0x7df4 WorldMap_SearchShortestRoute.c:121, WorldMap_SelectShortestRoute.c:5 */
    u8 selectedRouteEdges[0x20];    /* 0x7df8 WorldMap_FindRoute.c:51, WorldMap_SelectShortestRoute.c:31; */
                                    /*        length = gap to the next field */
    u8 searchRouteEdges[0x20];      /* 0x7e18 WorldMap_SearchShortestRoute.c:122, WorldMap_SelectShortestRoute.c:18,31; */
                                    /*        length = gap to the next field */
    s16 splinePointX[32];           /* 0x7e38 WorldMap_TravelAreaRoute.c:54,65, WorldMap_ShipLineTravelTask.c:46 */
    s16 splinePointY[32];           /* 0x7e78 WorldMap_TravelAreaRoute.c:55,66, WorldMap_ShipLineTravelTask.c:47 */
    u8 splineSolveWorkspace[0x84];  /* 0x7eb8 WorldMap_TravelAreaRoute.c:74-75, WorldMap_ShipLineTravelTask.c:52-53 */
    u8 xSplineCoefficients[0x210];  /* 0x7f3c WorldMap_TravelAreaRoute.c:74,91, WorldMap_ShipLineTravelTask.c:52 */
    u8 ySplineCoefficients[0x210];  /* 0x814c WorldMap_TravelAreaRoute.c:75,92, WorldMap_ShipLineTravelTask.c:53 */
    s32 splinePointCount;           /* 0x835c WorldMap_TravelAreaRoute.c:50,60,71 */
    WorldMapNodeEntry *nodeEntries; /* 0x8360 WorldMap_LoadAreaMap.c:184, WorldMap_ResetNodeEntryPositions.c:13 */
    s32 nodeCount;                  /* 0x8364 WorldMap_LoadAreaMap.c:185, WorldMap_UpdateAreaCursor.c:39 */
    u32 areaTexture;                /* 0x8368 WorldMap_HandleAreaTextureMessage.c:22,39 */
    u32 nodeGraTexture;             /* 0x836c WorldMap_DrawNodeImage.c:9, WorldMap_Exit.c:45-47 */
    u8 *nodeGraPixelBuffer;         /* 0x8370 0x600 bytes: WorldMap_LoadAreaMap.c:138, WorldMap_LoadNodeGraTexture.c:50,58 */
    u8 nodeGraPaletteSlot;          /* 0x8374 WorldMap_LoadNodeGraTexture.c:74,78 */
    u8 musicSelector;               /* 0x8375 0x26 when set, else 0x24: WorldMap_StartMusicChange.c:7, WorldMap_ChangeMusicTask.c:9 */
    s8 areaTextureHidden;           /* 0x8376 WorldMap_SetAreaTextureVisible.c:5, WorldMap_HandleAreaTextureMessage.c:33 */
    u8 unk_8377;                    /* 0x8377 */
    u32 areaViewOpacity;            /* 0x8378 0-31: WorldMap_EnterAreaView.c:78, WorldMap_HandleAreaTextureMessage.c:33-38 */
    s16 areaLabelTextObjectId;      /* 0x837c -1 = none: WorldMap_Init.c:123, WorldMap_CreateCursorAreaLabel.c:21,35 */
    u8 unk_837e[2];                 /* 0x837e */
    s32 areaLabelX;                 /* 0x8380 WorldMap_CreateCursorAreaLabel.c:36, WorldMap_UpdateEffectTransformsAndTextPosition.c:91 */
    s32 areaLabelY;                 /* 0x8384 WorldMap_CreateCursorAreaLabel.c:37, WorldMap_UpdateEffectTransformsAndTextPosition.c:92 */
    s16 nodeLabelTextObjectId;      /* 0x8388 -1 = none: WorldMap_Init.c:124, WorldMap_UpdateNodeInfoPanel.c:44, WorldMapMenus.c:272-274 */
    u8 unk_838a[2];                 /* 0x838a */
    s32 cursorAttractionFactorFx12; /* 0x838c WorldMap_RunAreaMap.c:162, WorldMap_UpdateAreaCursor.c:110 */
    s8 nodePanelVisibilityRequest;  /* 0x8390 WorldMap_UpdateNodeInfoPanel.c:73,80-81, WorldMapMenus.c:313 */
    s8 unk_8391;                    /* 0x8391 WorldMap_ProcessPendingActions.c:31,44, WorldMap_RunAreaMap.c:111, */
                                    /*        WorldMap_UpdateNodeStateEffect.c:49 */
    s8 nodePanelShown;              /* 0x8392 set and cleared with nodePanelVisibilityRequest: WorldMap_UpdateNodeInfoPanel.c:74,82; */
                                    /*        WorldMap_ProcessPendingActions.c:43 */
    s8 areaPanelVisibilityRequest;  /* 0x8393 WorldMap_Init.c:126, WorldMap_UpdateCursorAreaInfo.c:70,74-75, WorldMapMenus.c:252 */
    s32 unk_8394;                   /* 0x8394 -1 at WorldMap_Init.c:125 */
    s32 areaEfxChoice;              /* 0x8398 -1 at WorldMap_Init.c:127; WorldMap_UpdateAreaEfxChoiceCache.c:16-22, */
                                    /*        WorldMap_HandleAreaLabelMessage.c:40 */
    s32 areaViewActive;             /* 0x839c WorldMap_EnterAreaView.c:68, WorldMap_ExitAreaView.c:118, */
                                    /*        WorldMap_HandleAreaViewLayoutCMessage.c:37 */
    WorldMapAreaRect areaRects[WORLD_MAP_AREA_COUNT]; /* 0x83a0 WorldMap_HandleMapViewMessage.c:65-68, WorldMap_ExitAreaView.c:108; */
                                    /*        21 = gap to the next field and table 8's count */
    s8 areaIntensityPulseFlags[WORLD_MAP_AREA_COUNT]; /* 0x8448 WorldMap_HandleMapViewMessage.c:114,134,156 */
    u8 unk_845d[3];                 /* 0x845d */
    s32 areaPulseUpdatePhase;       /* 0x8460 WorldMap_HandleMapViewMessage.c:74,118-119, WorldMap_Main.c:80 */
    s32 areaPulseIntensityWeight;   /* 0x8464 WorldMap_HandleMapViewMessage.c:76-84, WorldMap_Main.c:81 */
    s32 areaPulseIncreasing;        /* 0x8468 WorldMap_HandleMapViewMessage.c:75,108,114, WorldMap_Main.c:82 */
    s32 nodeInfoPanelValue;         /* 0x846c UI element 0xd value: WorldMap_HandleNodeInfoPanelMessage.c:33, WorldMap_UpdateNodeInfoPanel.c:42 */
    s32 backgroundSoundPlayer;      /* 0x8470 WorldMap_Init.c:317-318,327-328 */
    s8 areaSelectionList[0x400];    /* 0x8474 WorldMap_BuildAreaJumpList.c:23,44,79, WorldMap_HandleCursorInput.c:16; */
                                    /*        length = gap to the next field */
    s32 areaSelectionCount;         /* 0x8874 WorldMap_BuildAreaJumpList.c:24,105, WorldMap_HandleCursorInput.c:8 */
    s32 areaSelectionIndex;         /* 0x8878 WorldMap_BuildAreaJumpList.c:25,100, WorldMap_HandleCursorInput.c:12-20 */
    WorldMapEffectSlot *areaViewEffectSlot; /* 0x887c WorldMap_HandleAreaViewLayoutCMessage.c:40-41, WorldMap_ExitAreaView.c:119-120 */
    s16 airLineMapX;                /* 0x8880 WorldMap_Init.c:244, WorldMap_HandleAirLineMessage.c:31 */
    s16 airLineMapY;                /* 0x8882 WorldMap_Init.c:245, WorldMap_HandleAirLineMessage.c:32 */
    s16 airLineFullWidth;           /* 0x8884 0xc8: WorldMap_Init.c:247, WorldMap_HandleAirLineMessage.c:35 */
    s16 airLineHeight;              /* 0x8886 WorldMap_Init.c:248, WorldMap_HandleAirLineMessage.c:47 */
    s16 airLineVisibleWidth;        /* 0x8888 WorldMap_HandleAirLineMessage.c:34,40, WorldMap_ShipLineTravelTask.c:91 */
    u8 bidderAssignmentCounts[0x21]; /* 0x888a by bidder id, 0-0x20 cleared: WorldMap_CountAssignmentsByBidder.c:13-17,27-28 */
    u8 unk_88ab;                    /* 0x88ab */
    s32 bidderCountTarget;          /* 0x88ac WorldMap_SeedAuctionBidderList.c:10 */
    s32 bidderCountLimit;           /* 0x88b0 WorldMap_SeedAuctionBidderList.c:11, WorldMap_TryAddBidder.c:25 */
    u8 choiceListData[WORLD_MAP_CHOICE_LIST_SIZE]; /* 0x88b4 cleared WorldMapMenus.c:45,60, WorldMap_RunNodeMenu.c:80-80,98 */
} WorldMapState;
SYSTEM_DATA_ASSERT_SIZE(WorldMapState, WORLD_MAP_STATE_SIZE);

#endif
