#include "types.h"

typedef struct {
    u32 w0;
} Item;

typedef struct {
    u8 pad0[8];
    Item *item[0x19];
    Item *w6c;
    u8 pad70[0xcc - 0x70];
    s32 wcc;
    u8 padd0[0x5ec - 0xd0];
    u16 h5ec;
    u8 pad5ee[0x608 - 0x5ee];
    s8 n;
    s8 cur;
    u8 pad60a[0x620 - 0x60a];
    s32 pad620 : 6;
    s32 f6 : 1;
} Self;

extern s32 HelpWindow_IsReady(void);
extern s32 HelpWindow_IsClosed(void);
extern s32 ItemInfo_IsDetailTransitioning(void);
extern BOOL PartyMenu_AdvanceUnitEntryIndex(Self *, s32);
extern BOOL PartyMenu_RetreatUnitEntryIndex(Self *, s32);
extern void PartyMenu_SelectUnitEntry(Self *, Item *);
extern void MenuUnitSprite_DisableAnimationTwentyFiveLooping(Item *);
extern s32 Obj_IsCurrentById(s32);
extern void Obj_ClearCurrentById(s32);
extern void Sound_PlayMenuEffect(s32);

s32 PartyMenu_HandleUnitCycleInput(Self *self, u32 keys, s32 flag) {
    s32 r4 = 0;
    s32 r5 = 0;
    if (HelpWindow_IsReady() == 0) {
        if (HelpWindow_IsClosed() == 0) {
            return 0xb;
        }
    }
    if (!self->f6) {
        return 0xb;
    }
    if (ItemInfo_IsDetailTransitioning() == 1) {
        return 0xb;
    }
    if (self->h5ec == 6 || self->h5ec == 5 || self->h5ec == 3 || self->h5ec == 0x14) {
        r5 = 1;
    }
    if (keys & 0x100) {
        r4 = PartyMenu_AdvanceUnitEntryIndex(self, r5);
    } else if (keys & 0x200) {
        r4 = PartyMenu_RetreatUnitEntryIndex(self, r5);
    }
    if (r4 != 0) {
        PartyMenu_SelectUnitEntry(self, self->item[self->cur]);
        if (flag != 0) {
            MenuUnitSprite_DisableAnimationTwentyFiveLooping(self->w6c);
        }
        if (self->wcc != -1) {
            if (Obj_IsCurrentById(self->wcc) != 0) {
                Obj_ClearCurrentById(self->wcc);
            }
        }
        Sound_PlayMenuEffect(8);
        return 0x11;
    }
    return 0xb;
}
