#include "types.h"
extern void func_020894f8(u32);
extern void Battle_RenumberUnits(void);
extern void EventScript_SetResumeCommandOffset(u32);
extern u32 EventScript_PeekQueuedScript(void);
extern void EventScript_SetResumeQueuedScriptId(u32);
extern void EventScript_SetSceneResumeFlag(u32);
extern void MapCursor_SetSuspended(u32);
extern void EventScript_RequestInputFadeOutResourceCleanup(void);
extern void func_02089508(void);
extern u32 EventScript_BeginSceneModeSequence(void);
s32 EventScript_OpBeginSceneModeSequence(u32 *o, u8 *p)
{
    func_020894f8(p[2]);
    if (p[2] == 2) {
        Battle_RenumberUnits();
        EventScript_SetResumeCommandOffset(o[4]);
        EventScript_SetResumeQueuedScriptId((u16)EventScript_PeekQueuedScript());
        EventScript_SetSceneResumeFlag(0);
        MapCursor_SetSuspended(0);
        return 0x23;
    }
    if (p[2] == 0x10) {
        EventScript_RequestInputFadeOutResourceCleanup();
        return 0x24;
    }
    func_02089508();
    o[7] = EventScript_BeginSceneModeSequence();
    o[2] = (u32)func_020894f8;
    if (o[7] != 0) return 0x14;
    func_020894f8(((u8 *)o)[0xc]);
    o[2] = 0;
    ((u8 *)o)[0xc] = 0;
    return 0x10;
}
