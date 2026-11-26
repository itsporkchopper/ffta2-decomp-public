#include "types.h"

typedef struct {
    u8 pad0[0xb9];
    s8 b9;
    s8 ba;
} Map;

typedef struct {
    u8 pad0[0x5ec];
    u16 h5ec;
} Rec;

typedef struct {
    u32 w0;
    u16 h4;
    u16 h6;
    s32 pad8 : 17;
    s32 f17 : 1;
} Ent;

typedef struct {
    u8 pad0[0x7c];
    Map *map;
    u8 pad80[4];
    Rec *rec;
    u8 pad88[0x208 - 0x88];
    s32 w208;
    u8 pad20c[6];
    u16 h212;
    u8 pad214[0x218 - 0x214];
    u8 *tab;
} Self;

typedef struct {
    u32 w0;
    u32 w4;
    s32 w8;
} Arg;

extern void *PartyMenu_GetSelectedEntry(Self *);
extern s32 Unit_GetProperty(void *, s32);
extern s32 Unit_PreviewEquipmentAbilityChange(void *, u32);
extern void Sound_PlayMenuHenseiEffect(s32);
extern void func_ov011_02134638(Self *);
extern void PartyMenu_ApplyAbilitySlotSelection(Self *, Arg *);

s32 PartyMenu_ProcessAbilitySlotSelection(Self *self, Arg *arg) {
    void *o = PartyMenu_GetSelectedEntry(self);
    Ent *e = (Ent *)(self->tab + 0x84 + arg->w8 * 12);
    u32 v;
    if (self->map != 0) {
        self->map->b9 = -1;
    }
    if (self->map != 0) {
        self->map->ba = -1;
    }
    if (self->w208 == 0x65) {
        if (self->map != 0) {
            self->map->ba = 10;
        }
        return 1;
    }
    if (self->rec->h5ec != 0x10) {
        if (self->map != 0) {
            self->map->ba = 10;
        }
        return 1;
    }
    if (e->f17) {
        if (self->map != 0) {
            self->map->ba = 10;
        }
        return 1;
    }
    if (self->w208 == 0x64) {
        v = e->h4;
        if (v == (u16)Unit_GetProperty(o, 0x29)) {
            Sound_PlayMenuHenseiEffect(0);
            func_ov011_02134638(self);
            return 0;
        }
        if (Unit_PreviewEquipmentAbilityChange(o, v) != 0) {
            if (self->map != 0) {
                self->map->ba = 11;
            }
            self->h212 = 0xcb26;
            return 2;
        }
    }
    PartyMenu_ApplyAbilitySlotSelection(self, arg);
    return 0;
}
