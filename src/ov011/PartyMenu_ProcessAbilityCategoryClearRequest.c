#include "types.h"

typedef struct {
    u8 pad0[0x9e];
    s16 h9e;
    u8 pad9[2];
    s16 ha2;
    s16 ha4;
    s16 ha6;
    s16 ha8;
} Rec;

typedef struct {
    u8 pad0[0x5ec];
    u16 h5ec;
} Inner;

typedef struct {
    u8 pad0[0x7c];
    Rec *rec;
    u8 pad80[4];
    Inner *in;
    u8 pad88[0x212 - 0x88];
    u16 h212;
    u8 pad214[4];
    u8 *tab;
} Self;

extern u8 *PartyMenu_GetSelectedEntry(void *);
extern s32 Unit_PreviewEquipmentAbilityChange(u8 *, s32);
extern void Sound_PlayMenuEffect(s32);
extern void func_ov011_02136310(void *, s32);

s32 PartyMenu_ProcessAbilityCategoryClearRequest(Self *self, s32 n) {
    Rec *r = self->rec;
    s32 idx;
    u8 *ent;
    u8 *o;
    if (r == 0) {
        idx = 0;
    } else {
        idx = r->h9e * (r->ha6 + r->ha4) + (r->ha8 + r->ha2);
    }
    ent = self->tab + idx * 0x94;
    o = PartyMenu_GetSelectedEntry(self);
    if (self->in->h5ec != 5) {
        return 0;
    }
    if (*(u16 *)(ent + 0x8c) == 0 || *(u16 *)(ent + 0x8e) == 0x60 || *(u16 *)(ent + 0x8e) == 0x62) {
        Sound_PlayMenuEffect(0xa);
        return 0;
    }
    if (*(u16 *)(ent + 0x8e) == 0x64 && Unit_PreviewEquipmentAbilityChange(o, 0) != 0) {
        self->h212 = 0xcb26;
        return 1;
    }
    func_ov011_02136310(self, n);
    return 0;
}
