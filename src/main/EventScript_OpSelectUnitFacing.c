#include "event_script_opcode.h"
extern u32 Unit_ResolveSelector(u32 a);
extern void Unit_GetTilePosition(u32 a, u8 *b, u8 *c);
extern u32 EventScript_GetEntryDataHeaderValue(u32 a);
extern u32 Unit_GetProperty(u32 a, u32 b);
extern u32 Unit_GetSavedBattleSlotDirection(u32 a);
extern u32 EventScript_GetDirectionTowardTile(u32 a, u32 b, u32 c);
extern u32 EventScript_QueueUnitTurn(u32 a, u32 b);
#pragma opt_lifetimes off
static inline s32 z(u32 a) { return Unit_GetProperty(a, 6) == 0; }
s32 EventScript_OpSelectUnitFacing(EventScriptContext *opcodeContext, u8 *command) {
    u8 *self = (u8 *)opcodeContext;
    u32 h;
    u32 a;
    u32 flag;
    u32 t;
    u8 s[2];
    a = 0; flag = 0;
    h = Unit_ResolveSelector(command[3]);
    switch (command[2]) {
    case 0:
        t = Unit_ResolveSelector(command[4]);
        if (t == 0) return 0x10;
        Unit_GetTilePosition(t, &s[1], &s[0]);
        flag = 1;
        break;
    case 1:
        flag = 1;
        s[1] = command[4] & 0xf;
        s[0] = (command[4] >> 4) & 0xf;
        break;
    case 2:
        a = (u8)EventScript_GetEntryDataHeaderValue(a);
        break;
    case 3:
        t = (u8)Unit_GetProperty(h, 2);
        if (t != 0) a = Unit_GetSavedBattleSlotDirection((u8)(t - 1));
        break;
    }
    if (flag != 0) a = EventScript_GetDirectionTowardTile(h, s[1], s[0]);
    h = EventScript_QueueUnitTurn(h, a);
    if (z(h)) return 0x10;
    *(u32 *)(self + 8) = h;
    return 0x1c;
}
