#include "event_script_opcode.h"
typedef struct { u8 a, b, c, d, e, f; } T;
extern void EfxAux_UpdateSavedNodePositions(void);
extern void EfxAux_ClearSavedPlaybackRecordByKey(void);
extern T *EfxAux_FindFreeSavedPlaybackRecord(void);
extern void EfxAux_CreateTilePositionedPlaybackNode(u32 a, u32 b, u32 c, s32 d, s32 e, s32 f);
s32 EventScript_OpApplyAuxPlaybackPositions(EventScriptContext *self, u8 *command) {
    T *t;
    if (command[2] == 0) {
        EfxAux_UpdateSavedNodePositions();
        return 0x10;
    }
    EfxAux_ClearSavedPlaybackRecordByKey();
    t = EfxAux_FindFreeSavedPlaybackRecord();
    t->a = command[2];
    t->b = command[3];
    t->c = command[4];
    t->d = command[5];
    t->e = command[6];
    t->f = command[7];
    if (t == 0) return 0x10;
    EfxAux_CreateTilePositionedPlaybackNode(t->a, t->b, t->c, (s8)t->d, (s8)t->e, (s8)t->f);
    return 0x10;
}
