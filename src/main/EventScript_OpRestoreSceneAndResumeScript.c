#include "event_script_opcode.h"
typedef struct S {
    u8 pad0[0x10];
    s32 f10;
    u8 *f14;
    s32 flag : 1;
} S;
extern s32 EventScript_MeasureCommandBlock(u8 *firstCommand, EventScriptOpcodeHandler terminatingHandler);
extern s32 EventScript_OpEnd(EventScriptContext *, u8 *);
extern u8 *Mem_AllocFromHeap(s32 a, s32 b, s32 c, s32 d);
extern void MI_CpuCopy8(u8 *cmd, u8 *p, s32 v);
extern void EventScript_GetSavedCursorTilePosition(u8 *a, u8 *b);
extern void MapCursor_SetTilePosition(s32 a, s32 b);
extern void EventScript_GetSavedMapViewPosition(s16 *a, s16 *b);
extern void Map_SetViewPosition(s32 a, s32 b);
extern void EventScript_ReleaseResourcesAndResetSelection(s32 a);
extern void EventScript_GetResumeEventFileIndex(void);
extern void EventScript_SetSavedEventFileIndexThunk(void);
extern void EventScript_GetSavedSceneResourceEntryId(void);
extern void EventScript_SetSceneResourceEntryId(void);
extern void EventScript_LoadResourcesFromSavedSelection(s32 a);
extern u32 *SaveData_GetSecondaryBlockThunk(void);
extern void SaveData_GetUnitFromSavedBattleSlotIndex(void);
extern void Battle_SetCurrentUnit(void);
extern void Mem_Free(u8 *p);
extern void EventScript_ClearQueue(void);
extern s32 EventScript_GetResumeQueuedScriptId(void);
extern void EventScript_Enqueue(s32 a);
extern u32 *EventScript_GetScriptOffsets(void);
extern s32 EventScript_PeekQueuedScript(void);
extern s32 EventScript_GetResumeCommandOffset(void);
extern void EventScript_SetSceneResumeFlag(s32 a);
extern void EventScript_SetSceneMode(s32 a);
extern void MapCursor_SetSuspended(s32 a);
s32 EventScript_OpRestoreSceneAndResumeScript(EventScriptContext *opcodeContext, u8 *cmd) {
    S *self = (S *)opcodeContext;
    switch (cmd[2]) {
    case 0: {
        u8 b[2];
        s16 c[2];
        s32 r = EventScript_MeasureCommandBlock(cmd, EventScript_OpEnd);
        s32 fl;
        s32 m = r;
        fl = r < 0 ? 0 : (m = r, 1);
        self->f14 = Mem_AllocFromHeap(2, m >= 0 ? m : -m, 2, fl);
        MI_CpuCopy8(cmd, self->f14, m);
        self->f10 = 0;
        self->flag = 1;
        EventScript_GetSavedCursorTilePosition(&b[1], &b[0]);
        MapCursor_SetTilePosition(b[1], b[0]);
        EventScript_GetSavedMapViewPosition(&c[1], &c[0]);
        Map_SetViewPosition(c[1], c[0]);
        EventScript_ReleaseResourcesAndResetSelection(0);
        EventScript_GetResumeEventFileIndex();
        EventScript_SetSavedEventFileIndexThunk();
        EventScript_GetSavedSceneResourceEntryId();
        EventScript_SetSceneResourceEntryId();
        EventScript_LoadResourcesFromSavedSelection(0);
        break;
    }
    case 1: {
        u32 *p = SaveData_GetSecondaryBlockThunk();
        *p &= ~0x200;
        SaveData_GetUnitFromSavedBattleSlotIndex();
        Battle_SetCurrentUnit();
        break;
    }
    case 2: {
        u32 *t;
        u32 *p;
        if (self->flag) {
            Mem_Free(self->f14);
            self->flag = 0;
        }
        EventScript_ClearQueue();
        EventScript_Enqueue((s16)EventScript_GetResumeQueuedScriptId());
        t = EventScript_GetScriptOffsets();
        self->f14 = (u8 *)t + t[EventScript_PeekQueuedScript()];
        self->f10 = EventScript_GetResumeCommandOffset();
        p = SaveData_GetSecondaryBlockThunk();
        *p &= ~0x200;
        EventScript_SetSceneResumeFlag(1);
        EventScript_SetSceneMode(2);
        MapCursor_SetSuspended(0);
        return 0x23;
    }
    }
    return 0x10;
}
