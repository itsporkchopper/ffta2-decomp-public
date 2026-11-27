#include "types.h"

typedef struct {
    u8 pad0[0x9e];
    s16 h9e;
    u8 pada0[2];
    s16 ha2;
    s16 ha4;
    s16 ha6;
    s16 ha8;
    u8 pada;
    u8 padab[0xb9 - 0xab];
    s8 bb9;
} O;

typedef struct {
    u8 pad0[0x6c];
    void *p6c;
} Q;

typedef struct Self Self;
struct Self {
    u8 pad0[0x7c];
    O *o;
    u8 pad80[0x84 - 0x80];
    Q *q;
    u8 pad88[0x1e8 - 0x88];
    void (*f1e8)(Self *);
    u8 pad1ec[0x212 - 0x1ec];
    u16 h212;
};

extern void PartyMenu_RestoreEntryEquipmentSnapshot(void *, s32);
extern void PartyMenu_ApplyBuiltEquipmentSet(Q *);
extern void ItemInfo_RequestRefresh(void);
extern void Sound_PlayMenuHenseiEffect(s32);
extern void PartyMenu_ApplyEquipmentSlotRemoval(Self *, void *);

s32 PartyMenu_ProcessEquipmentConfirmation(Self *self, s32 a) {
    u32 msg[3];
    if (self->h212 == 0xcb74) {
        if (a == 0) {
            PartyMenu_RestoreEntryEquipmentSnapshot(self->q->p6c, 1);
            if (self->f1e8 != 0) {
                self->f1e8(self);
            }
            ItemInfo_RequestRefresh();
            Sound_PlayMenuHenseiEffect(0);
        }
        return 1;
    }
    if (self->h212 == 0xcba0) {
        if (a == 0) {
            if (self->o != 0) {
                self->o->bb9 = -1;
            }
            PartyMenu_ApplyBuiltEquipmentSet(self->q);
            if (self->f1e8 != 0) {
                self->f1e8(self);
            }
            ItemInfo_RequestRefresh();
            Sound_PlayMenuHenseiEffect(0);
        }
        return 1;
    }
    if (a != 0) {
        return 0;
    }
    msg[1] = 0x8005;
    {
        O *o = self->o;
        s32 t;
        if (o == 0) {
            t = 0;
        } else {
            t = o->ha8 + o->ha2 + o->h9e * (o->ha6 + o->ha4);
        }
        msg[2] = t;
    }
    PartyMenu_ApplyEquipmentSlotRemoval(self, msg);
    return 0;
}
