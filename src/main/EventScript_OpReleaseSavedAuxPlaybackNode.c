#include "event_script_opcode.h"
extern void EfxAux_ClearSavedPlaybackRecordByKey(u32 a);
extern void EfxAux_RemoveTilePositionedPlaybackNodeByKey(u32 a);
s32 EventScript_OpReleaseSavedAuxPlaybackNode(EventScriptContext *self, u8 *p) {
    EfxAux_ClearSavedPlaybackRecordByKey(p[2]);
    EfxAux_RemoveTilePositionedPlaybackNodeByKey(p[2]);
    return 0x10;
}
