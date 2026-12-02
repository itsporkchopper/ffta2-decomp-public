#include "types.h"

typedef struct {
    u8 pad0[0x66];
    u16 changedSlotMask;
} PartyMenuEquipmentEntryAccess;

typedef struct {
    u8 pad0[0x6c];
    PartyMenuEquipmentEntryAccess *selectedEntry;
    u8 pad70[0x5ec - 0x70];
    u16 viewCode;
} PartyMenuEquipmentContextAccess;

typedef struct {
    u8 pad0[0x44];
    u16 h44[0x25];
} Obj;

typedef struct Self Self;
struct Self {
    u8 pad0[0x84];
    PartyMenuEquipmentContextAccess *context;
    u8 pad88[0x1e8 - 0x88];
    void (*f1e8)(Self *);
    u8 pad1ec[0x21c - 0x1ec];
    u32 fl;
};

extern Obj *PartyMenu_GetSelectedEntry(Self *);
extern void *Unit_GetProperty(void *, s32);
extern void MI_CpuCopy8(void *, void *, s32);
extern void Unit_ClearEquipmentSlot(void *, s32, s32);
extern void PartyMenu_ReleaseChangedEquipmentItem(void *, s32, s32);
extern void PartyMenu_DispatchWindowCallback(Self *, u32 *);
extern void Sound_PlayMenuHenseiEffect(s32);

void PartyMenu_ApplyEquipmentSlotRemoval(Self *self, u32 *msg) {
    u16 wordsBeforeClear[0x25];
    Obj *unit = PartyMenu_GetSelectedEntry(self);
    if (self->context->viewCode == 3) {
        Unit_ClearEquipmentSlot(unit, (u8)msg[2], 1);
    } else {
        s32 i;
        MI_CpuCopy8(Unit_GetProperty(unit, 0x25), wordsBeforeClear, 0x4a);
        Unit_ClearEquipmentSlot(unit, (u8)msg[2], 0);
        i = 0;
        goto cond;
body:
        {
            u16 wordBeforeClear = wordsBeforeClear[i];
            u16 old = unit->h44[i];
            if (old != wordBeforeClear) {
                unit->h44[i] = wordBeforeClear;
                PartyMenu_ReleaseChangedEquipmentItem(self->context->selectedEntry, (u8)i, 1);
                self->context->selectedEntry->changedSlotMask |= (u16)(1 << i);
                unit->h44[i] = old;
            }
        }
        i++;
cond:
        if (i < 0x25) goto body;
    }
    self->fl |= 0x800;
    if (self->f1e8 != 0) {
        self->f1e8(self);
    }
    self->fl &= ~0x800;
    PartyMenu_DispatchWindowCallback(self, msg);
    Sound_PlayMenuHenseiEffect(1);
}
