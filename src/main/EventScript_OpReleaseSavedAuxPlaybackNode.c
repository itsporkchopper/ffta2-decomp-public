#include "event_script_opcode.h"
extern void EfxAux_ClearSavedPlaybackRecordByKey(u32 a);
extern void EfxAux_RemoveTilePositionedPlaybackNodeByKey(u32 a);
s32 EventScript_OpReleaseSavedAuxPlaybackNode(EventScriptContext *self, u8 *command) {
    EfxAux_ClearSavedPlaybackRecordByKey(command[2]);
    EfxAux_RemoveTilePositionedPlaybackNodeByKey(command[2]);
    return 0x10;
}
