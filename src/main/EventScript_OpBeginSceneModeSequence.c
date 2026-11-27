#include "types.h"
extern void func_020894f8(u32);
extern void Battle_RenumberUnits(void);
extern void func_02091904(u32);
extern u32 EventScript_PeekQueuedScript(void);
extern void func_02091924(u32);
extern void func_0209194c(u32);
extern void MapCursor_SetSuspended(u32);
extern void func_0209c728(void);
extern void func_02089508(void);
extern u32 EventScript_BeginSceneModeSequence(void);
s32 EventScript_OpBeginSceneModeSequence(u32 *o, u8 *p)
{
    func_020894f8(p[2]);
    if (p[2] == 2) {
        Battle_RenumberUnits();
        func_02091904(o[4]);
        func_02091924((u16)EventScript_PeekQueuedScript());
        func_0209194c(0);
        MapCursor_SetSuspended(0);
        return 0x23;
    }
    if (p[2] == 0x10) {
        func_0209c728();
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
