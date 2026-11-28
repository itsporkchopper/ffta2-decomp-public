#include "event_script_opcode.h"
typedef struct {
    u8 b0, b1, b2, b3;
    u8 pad4[0xa];
    u16 he;
    u8 pad10[0xc];
    u8 b1c, b1d, b1e, b1f;
    u8 b20;
    u8 pad21[3];
} L;
extern void MI_CpuFill8(void *d, s32 v, u32 n);
extern u32 UnitRoster_CalculateBiasedGrowthAverage(u32 a);
extern u32 Unit_AdjustGeneratedGrowthStage(u32 a, u32 b);
extern s32 Unit_FindOrCreateAndPlaceFromConfig(L *l);
extern u8 *Battle_GetContext(void);
extern void UnitActor_GetOrCreateDefault(u8 *a, s32 p);
extern void Battle_AreResourceAndActorQueuesEmpty(void);
s32 EventScript_OpCreateAndPlaceUnit(EventScriptContext *opcodeContext, u8 *command)
{
    u32 *scriptView = (u32 *)opcodeContext;
    L l;
    s32 r6;
    u32 fl;
    MI_CpuFill8(&l, 0, 0x24);
    l.b0 = command[2];
    l.b1 = command[5];
    l.b1c = command[3] & 0xf;
    l.b1d = (command[3] >> 4) & 0xf;
    l.b1e = command[4] & 0xf;
    l.b1f = (command[4] >> 4) & 7;
    l.b20 = command[6];
    fl = (command[4] >> 7) & 1;
    switch (l.b1f) {
    case 1: l.he |= 1; break;
    case 2: l.he |= 4; break;
    case 4: l.he |= 0x20; break;
    }
    l.b3 = UnitRoster_CalculateBiasedGrowthAverage(l.he);
    l.b3 = Unit_AdjustGeneratedGrowthStage(l.b3, l.he);
    r6 = Unit_FindOrCreateAndPlaceFromConfig(&l);
    if (r6 == 0) return 0x10;
    UnitActor_GetOrCreateDefault(Battle_GetContext() + 0x1b8 + 0x9c00, r6);
    if (fl != 0) return 0x10;
    scriptView[7] = (u32)Battle_AreResourceAndActorQueuesEmpty;
    return 0x15;
}
