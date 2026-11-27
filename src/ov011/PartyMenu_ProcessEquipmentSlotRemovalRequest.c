#include "types.h"

typedef struct {
    u8 pad0[0x5ec];
    u16 hec;
} Q;

typedef struct {
    u8 pad0[0x8c];
    u16 h8c;
    u8 pad8e[0x94 - 0x8e];
} E;

typedef struct {
    u8 pad0[0x84];
    Q *q;
    u8 pad88[0x212 - 0x88];
    u16 h212;
    u8 pad214[0x218 - 0x214];
    E *e218;
} Self;

extern void *PartyMenu_GetSelectedEntry(Self *);
extern void Sound_PlayMenuEffect(s32);
extern s32 Unit_GetEquipmentSlotAbilityLossMask(void *, s32);
extern s32 PartyMenu_ApplyEquipmentSlotRemoval(Self *, u32 *);

s32 PartyMenu_ProcessEquipmentSlotRemovalRequest(Self *self, u32 *msg) {
    E *e = &self->e218[msg[2]];
    void *obj = PartyMenu_GetSelectedEntry(self);
    if (self->q->hec != 3 && self->q->hec != 0x14) {
        return 0;
    }
    if (e->h8c == 0) {
        Sound_PlayMenuEffect(0xa);
    } else {
        if (Unit_GetEquipmentSlotAbilityLossMask(obj, (u8)msg[2]) != 0) {
            self->h212 = 0xcb2a;
            return 1;
        }
        PartyMenu_ApplyEquipmentSlotRemoval(self, msg);
    }
    return 0;
}
