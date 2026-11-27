#include "types.h"

typedef struct {
    u32 w0;
} P;

typedef struct {
    u8 pad0[0x6c];
    P *p6c;
} Self;

extern s32 SaveData_GetFlag(s32);
extern s32 UnitRoster_CountUnits(void);
extern s32 Unit_FindFreeRecord(s32);
extern void MI_CpuCopy8(u32, s32, s32);
extern void Inventory_RegisterUnitEquipment(s32, s32);
extern void Unit_AssignNumber(s32);
extern void EventScript_SetPartyMenuRosterCopyComplete(s32);

s32 PartyMenu_CopySelectedUnitToRoster(Self *self) {
    s32 t;
    s32 r4;
    s32 r5;
    r5 = 2;
    r4 = 0x18;
    if (SaveData_GetFlag(0x36) != 0) {
        r4--;
        r5 = 1;
    }
    if (UnitRoster_CountUnits() >= r4) {
        return r5;
    }
    t = Unit_FindFreeRecord(0);
    MI_CpuCopy8(self->p6c->w0, t, 0x11c);
    Inventory_RegisterUnitEquipment(t, 1);
    Unit_AssignNumber(t);
    EventScript_SetPartyMenuRosterCopyComplete(1);
    return 0;
}
