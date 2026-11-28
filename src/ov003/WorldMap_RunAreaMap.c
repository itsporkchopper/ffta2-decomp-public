#pragma opt_propagation off
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#include "types.h"


typedef struct WorldMapAreaMapTaskPrefixView {
    u8 pad[0xc];
    void (*yieldFrames)(s32);
} WorldMapAreaMapTaskPrefixView;

typedef struct WorldMapAreaNodeRangeRecord {
    u8 b0, firstNodeId, lastNodeId, b3;
    u32 w4;
} WorldMapAreaNodeRangeRecord;

typedef struct E18 {
    u8 pad[0x18];
} E18;

typedef struct WorldMapAreaNodeRuntimeView {
    u8 pad0[0x14];
    s32 effectChoice;
    s32 globalNodeId;
    u8 pad1c[3];
    u8 b1f;
    u8 pad20[0x10];
} WorldMapAreaNodeRuntimeView;

typedef struct WorldMapAreaCursorEffectPrefixView {
    u8 pad[0x50];
    s32 playbackAndDrawingEnabled;
} WorldMapAreaCursorEffectPrefixView;

typedef struct WorldMapAreaMapRuntimeAccessView {
    u8 pad0[0xdc];
    u8 *areaMapData;
    u8 pade0[0x106 - 0xe0];
    s16 cursorNodeIndex, infoNodeIndex, cachedInfoNodeIndex, h10c;
    u8 pad10e[0x13c - 0x10e];
    WorldMapAreaNodeRangeRecord *areaNodeRanges;
    E18 *nodeDefinitionRecords;
    u8 pad144[0x164 - 0x144];
    u8 *nodeInfoPanel;
    u8 pad168[0x1bc - 0x168];
    WorldMapAreaCursorEffectPrefixView *cursorEffectSlot;
    s32 markerEffectSlotAddress;
    s32 firstAreaSlotAddress;
    u8 pad1c8[0x2d8 - 0x1c8];
    s32 requestedMarkerSequence, cachedMarkerSequence;
    u8 pad2e0[0x8360 - 0x2e0];
    WorldMapAreaNodeRuntimeView *nodeRuntimeEntries;
    s32 nodeCount;
    u8 pad8368[0x8388 - 0x8368];
    s16 nodeLabelTextObjectId;
    u8 pad838a[0x838c - 0x838a];
    s32 cursorAttractionFactorFx12;
    u8 pad8390;
    u8 b8391;
    u8 b8392;
} WorldMapAreaMapRuntimeAccessView;

extern WorldMapAreaMapRuntimeAccessView *gWorldMap;
extern s8 gWorldMapMainMenuResumeState;
extern s8 gWorldMapSaveLoadOptionsMenuResumeState;

extern void *Auction_GetSavedState(void);
extern void SaveData_SetByteVariable(s32, s32);
extern void WorldMap_LoadAreaMap(WorldMapAreaMapTaskPrefixView *);
extern s32 SaveData_GetByteVariable(s32);
extern void WorldMap_SetNodeSaveFlag4E0(s32, s32);
extern void WorldMap_UpdateNodeStateEffects(s32);
extern void WorldMap_ResetNodeEntryPositions(s32);
extern void WorldMap_DestroyAreaLabel(void);
extern void WorldMap_HideAreaInfoPanel(void);
extern void WorldMap_EnterAreaView(WorldMapAreaMapTaskPrefixView *, s32, void *, s32);
extern void WorldMap_LoadNodeGraTexture(s32, WorldMapAreaMapTaskPrefixView *);
extern s32 EventScript_ProcessSceneActionWithStatusChecks(s32);
extern s32 UiWindow_PreparePendingEntryResults(void);
extern void WorldMap_SetMenuButtonVisible(s32);
extern u32 WorldMap_HideMenuButtonOnAuctionPhaseMismatch(void);
extern void WorldMap_RunScreenFade(WorldMapAreaMapTaskPrefixView *, s32);
extern void WorldMap_ProcessPendingActions(WorldMapAreaMapTaskPrefixView *, s32, s32);
extern void WorldMap_UpdateAuctionState(WorldMapAreaMapTaskPrefixView *);
extern s32 WorldMap_HasPendingNodeStateEffects(void);
extern u16 Pad_GetPressed(void);
extern u16 Pad_GetHeld(void);
extern u16 Pad_GetRepeat(void);
extern u16 Touch_GetFlags(void);
extern s32 WorldMap_HitTestSelectedNode(void);
extern s32 WorldMap_IsMenuButtonTouched(void);
extern void Touch_ClearFlags(void);
extern u16 WorldMap_AddAreaMapTouchDirectionKeys(u32);
extern void WorldMap_RunMenu(WorldMapAreaMapTaskPrefixView *);
extern s32 WorldMap_UpdateAreaCursor(u32, u16, u16 *, s32, s32 *, s32);
extern void WorldMap_PlaySound(s32);
extern u32 WorldMap_ProcessNodeEventActions(WorldMapAreaMapTaskPrefixView *, s32, s32);
extern u32 WorldMap_PrepareLinkedAreaExit(E18 *);
extern void WorldMap_UpdateNodeInfoPanel(WorldMapAreaNodeRangeRecord *, WorldMapAreaMapTaskPrefixView *, s32);
extern void WorldMap_RunNodeMenu(WorldMapAreaMapTaskPrefixView *, s32, E18 *);
extern s32 WorldMap_FindRoute(u8 *, s32, s32, s32, s32);
extern u32 WorldMap_TravelAreaRoute(WorldMapAreaMapTaskPrefixView *, u8 *, u8 *, s32, s32, s32);
extern void WorldMap_DestroyNodeLabel(s32);
extern void WorldMap_SetNodeInfoPanelVisible(s32);
extern void *UiElement_FindById(void *, s32);
extern void UiText_SetString(void *, s32, s32);
extern void UiText_Clear(void *);
extern void WorldMap_ExitAreaView(WorldMapAreaMapTaskPrefixView *, s32);

void WorldMap_RunAreaMap(WorldMapAreaMapTaskPrefixView *taskContext, s32 animateAreaEntry)
{
    s32 keys;
    s32 noTouchedNode;
    u16 repeatedKeys;
    s32 i;
    u16 pressedOrSyntheticKeys;
    u16 touchFlags;
    WorldMapAreaNodeRangeRecord *areaNodeRange;
    u8 *areaMapData;
    u8 *nodeIdFieldBase;
    WorldMapAreaMapTaskPrefixView *yieldContext;
    s32 out;
    s32 cursorUpdateResult;
    s32 savedMarkerEffectSlotAddress;
    s32 prev;
    s32 cur;
    E18 *areaNodeDefinitions;
    s32 idx;
    s32 destinationNodeIndex;
    s32 nodeRuntimeEntryAddress;
    s32 nodeRuntimeEntryCount;
    s8 *mainMenuResumeStateAddress;
    s8 *saveLoadOptionsResumeStateAddress;
    u16 *pressedKeysAddress;
    s32 *pout;
    s32 cursorSoundId;
    s32 nodeSoundId;

    yieldContext = taskContext;
    Auction_GetSavedState();
    gWorldMap->cursorEffectSlot->playbackAndDrawingEnabled = 0;
    SaveData_SetByteVariable(0x14, 1);
    gWorldMap->nodeLabelTextObjectId = -1;
    gWorldMap->b8391 = 0;
    gWorldMap->b8392 = 0;
    WorldMap_LoadAreaMap(yieldContext);
    idx = SaveData_GetByteVariable(0x15);
    WorldMap_SetNodeSaveFlag4E0(idx, 1);
    i = 1;
    for (;;) {
        areaNodeRange = &gWorldMap->areaNodeRanges[i];
        if (areaNodeRange->firstNodeId <= idx && idx <= areaNodeRange->lastNodeId) {
            areaNodeDefinitions = &gWorldMap->nodeDefinitionRecords[areaNodeRange->firstNodeId];
            idx -= areaNodeRange->firstNodeId;
            break;
        }
        i++;
    }
    nodeRuntimeEntryAddress = (s32)gWorldMap->nodeRuntimeEntries;
    nodeRuntimeEntryCount = gWorldMap->nodeCount;
    i = 0;
    goto c1;
b1:
    {
        s32 nodeByteOffset = i * 0x30;
        if (idx != *(s32 *)(nodeIdFieldBase + nodeByteOffset) && *(s32 *)((u8 *)nodeRuntimeEntryAddress + nodeByteOffset + 0x14) == 9) {
            WorldMap_SetNodeSaveFlag4E0(*(s32 *)(nodeIdFieldBase + nodeByteOffset), 1);
        }
    }
    i++;
c1:
    nodeIdFieldBase = (u8 *)nodeRuntimeEntryAddress + 0x18;
    if (i < nodeRuntimeEntryCount) goto b1;
    WorldMap_UpdateNodeStateEffects(1);
    WorldMap_ResetNodeEntryPositions(idx);
    areaMapData = gWorldMap->areaMapData;
    WorldMap_DestroyAreaLabel();
    WorldMap_HideAreaInfoPanel();
    gWorldMap->cursorNodeIndex = idx;
    gWorldMap->h10c = gWorldMap->cursorNodeIndex;
    gWorldMap->infoNodeIndex = gWorldMap->cursorNodeIndex;
    gWorldMap->cachedInfoNodeIndex = -1;
    WorldMap_EnterAreaView(yieldContext, animateAreaEntry, areaMapData + 8, idx);
    WorldMap_LoadNodeGraTexture(gWorldMap->infoNodeIndex, yieldContext);
    i = EventScript_ProcessSceneActionWithStatusChecks(0xc);
    if (UiWindow_PreparePendingEntryResults() == 1 || i != 0) {
        WorldMap_SetMenuButtonVisible(0);
    }
    WorldMap_HideMenuButtonOnAuctionPhaseMismatch();
    if (animateAreaEntry == 0 && gWorldMapMainMenuResumeState == 0 && gWorldMapSaveLoadOptionsMenuResumeState == 0) {
        WorldMap_RunScreenFade(yieldContext, 0);
    }
    savedMarkerEffectSlotAddress = gWorldMap->markerEffectSlotAddress;
    gWorldMap->markerEffectSlotAddress = gWorldMap->firstAreaSlotAddress;
    gWorldMap->cursorAttractionFactorFx12 = 0;
    gWorldMap->cachedMarkerSequence = 1;
    gWorldMap->requestedMarkerSequence = 0;
    yieldContext->yieldFrames(2);
    WorldMap_ProcessPendingActions(yieldContext, 0xc, i);
    WorldMap_HideMenuButtonOnAuctionPhaseMismatch();
    yieldContext->yieldFrames(1);
    gWorldMap->cursorEffectSlot->playbackAndDrawingEnabled = 1;
    mainMenuResumeStateAddress = &gWorldMapMainMenuResumeState;
    saveLoadOptionsResumeStateAddress = &gWorldMapSaveLoadOptionsMenuResumeState;
    pressedKeysAddress = &pressedOrSyntheticKeys;
    pout = &out;
    cursorSoundId = 6;
    nodeSoundId = 10;
    cur = gWorldMap->nodeCount;
    keys = (s32)gWorldMap->nodeRuntimeEntries;
    i = 0;
    goto c2;
b2:
    ((WorldMapAreaNodeRuntimeView *)keys)->b1f = 1;
    keys += 0x30;
    i++;
c2:
    if (i < cur) goto b2;
    cur = -1;
    noTouchedNode = cur;
    prev = 1;
    gWorldMap->b8391 = prev;
    for (;;) {
        WorldMap_UpdateAuctionState(yieldContext);
        if (WorldMap_HasPendingNodeStateEffects() != 0) {
            pressedOrSyntheticKeys = 0;
            keys = 0;
            repeatedKeys = 0;
            touchFlags = 0;
        } else {
            pressedOrSyntheticKeys = Pad_GetPressed();
            keys = Pad_GetHeld();
            repeatedKeys = Pad_GetRepeat();
            touchFlags = Touch_GetFlags();
        }
        if (keys == 0 && touchFlags != 0) {
            if (touchFlags & 4) {
                cur = WorldMap_HitTestSelectedNode();
            } else if (touchFlags & 2) {
                if (WorldMap_IsMenuButtonTouched() != 0) {
                    pressedOrSyntheticKeys = 0x400;
                } else if (cur == gWorldMap->cursorNodeIndex) {
                    pressedOrSyntheticKeys = 1;
                    Touch_ClearFlags();
                }
            } else if (touchFlags & 1) {
                keys = WorldMap_AddAreaMapTouchDirectionKeys(keys);
            }
        }
        if ((pressedOrSyntheticKeys & 0x400) || *mainMenuResumeStateAddress > 0 || *saveLoadOptionsResumeStateAddress > 0) {
            WorldMap_RunMenu(yieldContext);
        }
        out = 0;
        cursorUpdateResult = WorldMap_UpdateAreaCursor(keys, repeatedKeys, pressedKeysAddress, areaNodeRange->firstNodeId, pout, idx);
        if (prev != out && (prev = out) != 0) {
            if (idx != cur) cur = noTouchedNode;
            WorldMap_PlaySound(cursorSoundId);
        }
        if (cursorUpdateResult >= 0 && gWorldMap->cursorNodeIndex == idx && (pressedOrSyntheticKeys & 1)) {
            gWorldMap->cursorEffectSlot->playbackAndDrawingEnabled = 0;
            if (WorldMap_ProcessNodeEventActions(yieldContext, idx, 1) & 1) {
                switch (WorldMap_HideMenuButtonOnAuctionPhaseMismatch()) { case 0: goto L_db18; }
                goto L_db28;
            }
            gWorldMap->cursorEffectSlot->playbackAndDrawingEnabled = 1;
            keys = gWorldMap->nodeRuntimeEntries[idx].effectChoice;
            if (keys == 9) {
                if ((keys = WorldMap_PrepareLinkedAreaExit(&areaNodeDefinitions[idx])) != 0) goto done;
            } else {
                switch (keys) {
                case 5: case 6: case 8: case 17: case 18: case 19: case 20:
                    WorldMap_UpdateNodeInfoPanel(areaNodeRange, yieldContext, 0);
                    WorldMap_RunNodeMenu(yieldContext, keys, &areaNodeDefinitions[idx]);
                    break;
                case 10: case 11:
                    WorldMap_PlaySound(nodeSoundId);
                    break;
                }
            }
        }
        WorldMap_UpdateNodeInfoPanel(areaNodeRange, yieldContext, 1);
        if (cursorUpdateResult >= 0 && (destinationNodeIndex = gWorldMap->cursorNodeIndex, destinationNodeIndex != idx) && (pressedOrSyntheticKeys & 1)) {
            if (WorldMap_FindRoute(areaMapData, idx, destinationNodeIndex, 1, areaNodeRange->firstNodeId) == 1) {
                WorldMap_PlaySound(1);
                gWorldMap->cursorEffectSlot->playbackAndDrawingEnabled = 0;
                if (WorldMap_TravelAreaRoute(yieldContext, areaMapData, areaMapData + 8, idx, gWorldMap->cursorNodeIndex, areaNodeRange->firstNodeId) == 0) {
                L_db18:
                    gWorldMap->cursorEffectSlot->playbackAndDrawingEnabled = 1;
                }
            L_db28:
                idx = gWorldMap->cursorNodeIndex;
                gWorldMap->requestedMarkerSequence = 1;
                gWorldMap->cachedMarkerSequence = 0;
                keys = gWorldMap->nodeRuntimeEntries[idx].effectChoice;
                if (keys == 9) {
                    if ((keys = WorldMap_PrepareLinkedAreaExit(&areaNodeDefinitions[idx])) != 0) goto done;
                } else {
                    switch (keys) {
                    case 5: case 6: case 8: case 17: case 18: case 19: case 20:
                        WorldMap_UpdateNodeInfoPanel(areaNodeRange, yieldContext, 2);
                        WorldMap_RunNodeMenu(yieldContext, keys, &areaNodeDefinitions[idx]);
                        break;
                    }
                }
            }
        }
        WorldMap_UpdateNodeStateEffects(1);
        yieldContext->yieldFrames(1);
    }
done:
    gWorldMap->cursorEffectSlot->playbackAndDrawingEnabled = 0;
    gWorldMap->markerEffectSlotAddress = savedMarkerEffectSlotAddress;
    gWorldMap->cachedMarkerSequence = 0;
    gWorldMap->requestedMarkerSequence = 0;
    WorldMap_DestroyNodeLabel(0);
    gWorldMap->b8392 = 0;
    gWorldMap->b8391 = 0;
    WorldMap_SetNodeInfoPanelVisible(0);
    {
        void *textElement;
        textElement = UiElement_FindById(gWorldMap->nodeInfoPanel + 0x24, 0xb);
        UiText_SetString(textElement, 0, 0);
        UiText_Clear(textElement);
        textElement = UiElement_FindById(gWorldMap->nodeInfoPanel + 0x24, 0xe);
        UiText_SetString(textElement, 0, 0);
        UiText_Clear(textElement);
        textElement = UiElement_FindById(gWorldMap->nodeInfoPanel + 0x24, 0xf);
        UiText_SetString(textElement, 0, 0);
        UiText_Clear(textElement);
        textElement = UiElement_FindById(gWorldMap->nodeInfoPanel + 0x24, 0x10);
        UiText_SetString(textElement, 0, 0);
        UiText_Clear(textElement);
    }
    WorldMap_PlaySound(0x8002);
    SaveData_SetByteVariable(0x14, 0);
    WorldMap_ExitAreaView(yieldContext, keys);
    gWorldMap->cursorEffectSlot->playbackAndDrawingEnabled = 1;
}
