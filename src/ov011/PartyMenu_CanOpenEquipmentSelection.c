#include "types.h"

typedef struct {
    u32 pad : 2;
    u32 f2 : 1;
} G;

typedef struct {
    u8 pad0[0x5f4];
    u32 w5f4;
} Q;

typedef struct {
    u8 pad0[0x84];
    Q *q;
} Self;

extern s32 Inventory_HasOwnedEquipment(void);
extern G *SaveData_GetMenuOptionFlags(void);
extern void *PartyMenu_GetSelectedEntry(Self *);
extern s32 Inventory_CountOwnedEquipmentEntries(void);
extern s32 Inventory_CountOwnedCategorySevenEntries(void);
extern s32 Inventory_GetOwnedEntryByOrdinal(s32);
extern void Unit_CheckEquipmentCandidate(void *, s32, u32, s32 *);

s32 PartyMenu_CanOpenEquipmentSelection(Self *self) {
    void *obj;
    s32 i;
    s32 n;
    s32 out;
    s32 a;
    if (Inventory_HasOwnedEquipment() == 0) {
        return 0;
    }
    if (!SaveData_GetMenuOptionFlags()->f2) {
        return 1;
    }
    obj = PartyMenu_GetSelectedEntry(self);
    if (obj == 0) {
        return 0;
    }
    a = Inventory_CountOwnedEquipmentEntries();
    n = a + Inventory_CountOwnedCategorySevenEntries();
    i = 0;
    goto cond;
body:
    Unit_CheckEquipmentCandidate(obj, Inventory_GetOwnedEntryByOrdinal(i), (u8)self->q->w5f4, &out);
    if (out != 0) {
        return 1;
    }
    i++;
cond:
    if (i < n) goto body;
    return 0;
}
