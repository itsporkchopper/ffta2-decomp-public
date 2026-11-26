#include "types.h"

typedef struct {
    u8 pad0[0x9e];
    s16 h9e;
    u8 pad9[2];
    s16 ha2;
    s16 ha4;
    s16 ha6;
    s16 ha8;
} PartyMenuAbilityCategoryGridAccess;

typedef struct {
    u8 pad0[0x5ec];
    u16 viewCode;
} PartyMenuAbilityCategoryContextAccess;

typedef struct {
    u8 pad0[0x7c];
    PartyMenuAbilityCategoryGridAccess *listChild;
    u8 pad80[4];
    PartyMenuAbilityCategoryContextAccess *context;
    u8 pad88[0x212 - 0x88];
    u16 h212;
    u8 pad214[4];
    u8 *rowStorage;
} PartyMenuAbilityCategoryClearAccess;

extern u8 *PartyMenu_GetSelectedEntry(void *);
extern s32 Unit_PreviewEquipmentAbilityChange(u8 *, s32);
extern void Sound_PlayMenuEffect(s32);
extern void PartyMenu_ApplyAbilityCategoryClear(void *, s32);

s32 PartyMenu_ProcessAbilityCategoryClearRequest(PartyMenuAbilityCategoryClearAccess *self, s32 n) {
    PartyMenuAbilityCategoryGridAccess *listChild = self->listChild;
    s32 idx;
    u8 *categoryRow;
    u8 *unit;
    if (listChild == 0) {
        idx = 0;
    } else {
        idx = listChild->h9e * (listChild->ha6 + listChild->ha4) + (listChild->ha8 + listChild->ha2);
    }
    categoryRow = self->rowStorage + idx * 0x94;
    unit = PartyMenu_GetSelectedEntry(self);
    if (self->context->viewCode != 5) {
        return 0;
    }
    if (*(u16 *)(categoryRow + 0x8c) == 0 || *(u16 *)(categoryRow + 0x8e) == 0x60 || *(u16 *)(categoryRow + 0x8e) == 0x62) {
        Sound_PlayMenuEffect(0xa);
        return 0;
    }
    if (*(u16 *)(categoryRow + 0x8e) == 0x64 && Unit_PreviewEquipmentAbilityChange(unit, 0) != 0) {
        self->h212 = 0xcb26;
        return 1;
    }
    PartyMenu_ApplyAbilityCategoryClear(self, n);
    return 0;
}
