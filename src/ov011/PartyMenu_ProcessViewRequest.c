#include "types.h"

typedef struct {
    u32 pad0[0x204 / 4];
    u32 w204;
    u32 w208;
    u32 w20c;
} Obj;

typedef struct {
    u8 pad0[0xc8];
    u32 wc8;
    s32 wcc;
    u8 pad_d0[0x5ec - 0xd0];
    u16 h5ec;
    u16 h5ee;
    u8 pad5f0[4];
    u32 w5f4;
    u32 w5f8;
    u32 w5fc;
    u8 pad600[0x620 - 0x600];
    s32 pad620_0 : 1;
    s32 f1 : 1;
} Self;

extern void func_020a0798(s32);
extern void MapCursor_SetSuspended(s32);
extern s32 func_0208ac10(void);
extern void Sound_PlayMenuEffect(s32);
extern s32 func_ov011_0213dcd8(Self *, s32, s32, s32, s32);
extern s32 Obj_GetStateById(s32);
extern void Obj_RequestOpenById(s32);
extern void Obj_SetCurrentById(s32);
extern void PartyMenu_UpdateTextPanel(Self *);
extern s32 func_020e02d4(s32);
extern s32 func_ov011_0213e178(Self *);
extern void PartyMenu_UpdateChoiceAvailability(Self *);
extern void *PartyMenu_GetSlotObject(Self *, s32);
extern void PartyMenu_SetActionRequestCode(void *, u16);
extern void UiObj_ShowTree(void *);
extern void PartyMenu_SetEquipmentWindowParameters(void *, u32, u32);
extern void PartyMenu_ShowWindowAndChildren(Obj *);

s32 PartyMenu_ProcessViewRequest(Self *self) {
    Obj *p;
    void *q;
    p = 0;
    self->wc8 = 0;
    switch (self->h5ec) {
    case 1:
        self->w5f4 = -1;
        self->w5f8 = -1;
        self->w5fc = -1;
        func_020a0798(4);
        MapCursor_SetSuspended(0);
        if (func_0208ac10() == 5) {
            Sound_PlayMenuEffect(0xc);
            self->h5ee = 0x14;
            return 0xf;
        }
        func_ov011_0213dcd8(self, 1, 0, 1, 1);
        if (self->wcc != -1) {
            if (Obj_GetStateById(self->wcc) == 5) {
                Obj_RequestOpenById(self->wcc);
                Obj_SetCurrentById(self->wcc);
                if (func_0208ac10() == 0 || func_0208ac10() == 4 || func_0208ac10() == 6) {
                    PartyMenu_UpdateTextPanel(self);
                }
            }
            if (func_020e02d4(0) == 0) {
                return 0x11;
            }
            return 0xb;
        }
        self->wcc = func_ov011_0213e178(self);
        PartyMenu_UpdateChoiceAvailability(self);
        Obj_RequestOpenById(self->wcc);
        Obj_SetCurrentById(self->wcc);
        return 0xb;
    case 2:
    case 3:
    case 20:
        p = PartyMenu_GetSlotObject(self, 0);
        break;
    case 13:
        p = PartyMenu_GetSlotObject(self, 6);
        break;
    case 14:
    case 18:
    case 19:
    case 22:
        p = PartyMenu_GetSlotObject(self, 7);
        break;
    case 4:
    case 5:
        p = PartyMenu_GetSlotObject(self, 1);
        break;
    case 15:
        p = PartyMenu_GetSlotObject(self, 0xb);
        break;
    case 16:
        p = PartyMenu_GetSlotObject(self, 0xd);
        break;
    case 17:
        p = PartyMenu_GetSlotObject(self, 0xc);
        break;
    case 9:
        p = PartyMenu_GetSlotObject(self, 2);
        break;
    case 6:
        p = PartyMenu_GetSlotObject(self, 5);
        break;
    case 8:
    case 10:
    case 12:
        q = PartyMenu_GetSlotObject(self, 3);
        if (q != 0) {
            PartyMenu_SetActionRequestCode(q, self->h5ec);
            UiObj_ShowTree(q);
            return 0x10;
        }
        break;
    case 7:
        q = PartyMenu_GetSlotObject(self, 4);
        if (q != 0) {
            UiObj_ShowTree(q);
            return 0x10;
        }
        break;
    case 21:
        q = PartyMenu_GetSlotObject(self, 0xe);
        if (q != 0) {
            PartyMenu_SetEquipmentWindowParameters(q, self->w5f4, self->w5f8);
            UiObj_ShowTree(q);
            return 0x10;
        }
        break;
    }
    if (p != 0) {
        { u32 z = self->w5fc; u32 y = self->w5f8; u32 x = self->w5f4;
        p->w204 = x;
        p->w208 = y;
        p->w20c = z; }
        PartyMenu_ShowWindowAndChildren(p);
        return 0x10;
    }
    self->f1 = 0;
    return 0x10;
}
