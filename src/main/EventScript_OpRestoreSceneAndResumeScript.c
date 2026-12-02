#include "event_script_context.h"
#include "save_data.h"
extern EventScriptOpcodeFunction EventScript_OpEnd;
extern u8 *Mem_AllocFromHeap(s32 heapId, s32 size, s32 unusedParameter, s32 fromFront);
extern void MI_CpuCopy8(u8 *sourceAddress, u8 *destination, s32 byteCount);
extern void EventScript_GetSavedCursorTilePosition(u8 *tileXOut, u8 *tileYOut);
extern void MapCursor_SetTilePosition(s32 tileX, s32 tileY);
extern void EventScript_GetSavedMapViewPosition(s16 *viewXOut, s16 *viewYOut);
extern void Map_SetViewPosition(s32 viewX, s32 viewY);
extern void EventScript_ReleaseResourcesAndResetSelection(s32 clearSavedSelection);
extern u16 EventScript_GetResumeEventFileIndex(void);
extern void EventScript_SetSavedEventFileIndexThunk(u16 eventFileIndex);
extern u16 EventScript_GetSavedSceneResourceEntryId(void);
extern void EventScript_SetSceneResourceEntryId(u16 sceneResourceEntryId);
extern void EventScript_LoadResourcesFromSavedSelection(s32 selectionMode);
extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk(void);
extern u32 SaveData_GetUnitFromSavedBattleSlotIndex(void);
extern void Battle_SetCurrentUnit(u32 unitAddress);
extern void Mem_Free(u8 *ptr);
extern void EventScript_ClearQueue(void);
extern s32 EventScript_GetResumeQueuedScriptId(void);
extern void EventScript_Enqueue(s32 scriptId);
extern u32 *EventScript_GetScriptOffsets(void);
extern s32 EventScript_PeekQueuedScript(void);
extern s32 EventScript_GetResumeCommandOffset(void);
extern void EventScript_SetSceneResumeFlag(s32 sceneResumeFlag);
extern void EventScript_SetSceneMode(s32 sceneMode);
extern void MapCursor_SetSuspended(s32 suspended);
s32 EventScript_OpRestoreSceneAndResumeScript(EventScriptContext *opcodeContext, u8 *cmd) {
    switch (cmd[2]) {
    case 0: {
        u8 savedCursorTile[2];
        s16 savedViewPosition[2];
        s32 commandBlockByteCount = EventScript_MeasureCommandBlock(cmd, EventScript_OpEnd);
        s32 fromFront;
        s32 byteCount = commandBlockByteCount;
        fromFront = commandBlockByteCount < 0 ? 0 : (byteCount = commandBlockByteCount, 1);
        opcodeContext->programBase = Mem_AllocFromHeap(2, byteCount >= 0 ? byteCount : -byteCount, 2, fromFront);
        MI_CpuCopy8(cmd, opcodeContext->programBase, byteCount);
        opcodeContext->commandOffset = 0;
        opcodeContext->ownsProgramBuffer = 1;
        EventScript_GetSavedCursorTilePosition(&savedCursorTile[1], &savedCursorTile[0]);
        MapCursor_SetTilePosition(savedCursorTile[1], savedCursorTile[0]);
        EventScript_GetSavedMapViewPosition(&savedViewPosition[1], &savedViewPosition[0]);
        Map_SetViewPosition(savedViewPosition[1], savedViewPosition[0]);
        EventScript_ReleaseResourcesAndResetSelection(0);
        EventScript_SetSavedEventFileIndexThunk(
            EventScript_GetResumeEventFileIndex());
        EventScript_SetSceneResourceEntryId(EventScript_GetSavedSceneResourceEntryId());
        EventScript_LoadResourcesFromSavedSelection(0);
        break;
    }
    case 1: {
        SaveSecondaryBlock *secondarySaveBlock = SaveData_GetSecondaryBlockThunk();
        secondarySaveBlock->controlFlags.preserveSavedState = 0;
        Battle_SetCurrentUnit(SaveData_GetUnitFromSavedBattleSlotIndex());
        break;
    }
    case 2: {
        u32 *scriptOffsets;
        SaveSecondaryBlock *secondarySaveBlock;
        if (opcodeContext->ownsProgramBuffer) {
            Mem_Free(opcodeContext->programBase);
            opcodeContext->ownsProgramBuffer = 0;
        }
        EventScript_ClearQueue();
        EventScript_Enqueue((s16)EventScript_GetResumeQueuedScriptId());
        scriptOffsets = EventScript_GetScriptOffsets();
        opcodeContext->programBase = (u8 *)scriptOffsets + scriptOffsets[EventScript_PeekQueuedScript()];
        opcodeContext->commandOffset = EventScript_GetResumeCommandOffset();
        secondarySaveBlock = SaveData_GetSecondaryBlockThunk();
        secondarySaveBlock->controlFlags.preserveSavedState = 0;
        EventScript_SetSceneResumeFlag(1);
        EventScript_SetSceneMode(2);
        MapCursor_SetSuspended(0);
        return 0x23;
    }
    }
    return 0x10;
}
