#include "event_script_opcode.h"
typedef struct { u8 key, tileX, tileY, worldXOffset, worldHeightOffset, worldZOffset; } SavedAuxPlaybackRecord;
extern void EfxAux_UpdateSavedNodePositions(void);
extern void EfxAux_ClearSavedPlaybackRecordByKey(u32 key);
extern SavedAuxPlaybackRecord *EfxAux_FindFreeSavedPlaybackRecord(void);
extern void EfxAux_CreateTilePositionedPlaybackNode(u32 key, u32 tileX, u32 tileY, s32 worldXOffset, s32 worldHeightOffset, s32 worldZOffset);
s32 EventScript_OpApplyAuxPlaybackPositions(EventScriptContext *self, u8 *command) {
    SavedAuxPlaybackRecord *savedRecord;
    if (command[2] == 0) {
        EfxAux_UpdateSavedNodePositions();
        return 0x10;
    }
    EfxAux_ClearSavedPlaybackRecordByKey(command[2]);
    savedRecord = EfxAux_FindFreeSavedPlaybackRecord();
    savedRecord->key = command[2];
    savedRecord->tileX = command[3];
    savedRecord->tileY = command[4];
    savedRecord->worldXOffset = command[5];
    savedRecord->worldHeightOffset = command[6];
    savedRecord->worldZOffset = command[7];
    if (savedRecord == 0) return 0x10;
    EfxAux_CreateTilePositionedPlaybackNode(savedRecord->key, savedRecord->tileX, savedRecord->tileY, (s8)savedRecord->worldXOffset, (s8)savedRecord->worldHeightOffset, (s8)savedRecord->worldZOffset);
    return 0x10;
}
