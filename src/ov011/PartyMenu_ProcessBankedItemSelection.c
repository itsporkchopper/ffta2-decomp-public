#include "types.h"

typedef struct {
    u16 *a;
    u32 b;
    u32 c;
    s32 f0 : 1;
    s32 f1 : 1;
} Slot;

typedef struct {
    Slot s[0x90];
    u8 order[0x92];
    s16 cur;
    u8 pad[0x998 - 0x994];
} Bank;

typedef struct {
    u32 lo : 8;
    u32 mid : 8;
    u32 f16 : 1;
} Fl;

typedef struct {
    s8 bank;
    u8 b1;
    u8 b2;
    u8 b3;
    u8 pad4[2];
    s16 h6;
    Bank banks[8];
    u8 pad[0x440];
    Fl fl;
} St;

typedef struct {
    u8 pad[0x7c];
    u8 *f7c;
    u8 pad2[0xb9 - 0x80];
    s8 b9;
    s8 ba;
} Sub;

typedef struct {
    u8 pad[0x7c];
    Sub *sub;
    u8 pad2[0x212 - 0x80];
    u16 h212;
    u8 pad3[0x218 - 0x214];
    St *st;
    s32 pad21c : 17;
    s32 f21c : 1;
} Obj;

typedef struct { u8 pad[8]; s32 idx; } Msg;

extern void *PartyMenu_GetSelectedEntry(void *);
extern void Sound_PlayMenuHenseiEffect(s32);
extern void Sound_PlayMenuEffect(s32);
extern void Inventory_MoveEntryToEntryPosition(void *, void *);
extern void PartyMenu_BuildBankedItemRows(void *);
extern void PartyMenu_UpdateVisibleBankItemIcons(void *);
extern void UiElements_ClearTextUploadMarks(void *);
extern s32 Unit_GetEquipmentSlotAbilityLossMask(void *, u32);
typedef struct { u32 f0 : 1; u32 f1 : 1; u32 f2 : 1; } Gf;
extern Gf *SaveData_GetMenuOptionFlags(void);
extern void PartyMenu_BeginLinkedWindowHide(void *);
extern void PartyMenu_EquipSelectedBankedItem(void *, void *);
extern u32 PartyMenu_SelectItemValidationMessageId(u32, u32);

s32 PartyMenu_ProcessBankedItemSelection(Obj *o, Msg *m)
{
    St *st = o->st;
    u8 *r0;
    u32 slot;
    Slot *e;
    Bank *bank;
    bank = &st->banks[st->bank];
    slot = bank->order[m->idx];
    e = &bank->s[slot];
    r0 = PartyMenu_GetSelectedEntry(o);

    if (o->sub != 0) {
        o->sub->b9 = -1;
    }
    if (o->sub != 0) {
        o->sub->ba = -1;
    }
    if (st->b3 == 2) {
        return 1;
    }
    if (st->b3 == 1) {
        if (e->f1) {
            Sound_PlayMenuHenseiEffect(3);
            e->f1 = 0;
            if (bank->cur != m->idx) {
                Inventory_MoveEntryToEntryPosition(bank->s[m->idx].a, bank->s[bank->cur].a);
                PartyMenu_BuildBankedItemRows(o);
                PartyMenu_UpdateVisibleBankItemIcons(o);
                if (o->sub != 0 && o->sub->f7c != 0) {
                    UiElements_ClearTextUploadMarks(o->sub->f7c + 0x24);
                }
            }
            st->fl.f16 = 0;
        } else {
            u8 *s;
            s32 v;
            st->h6 = -1;
            st->fl.f16 = 1;
            s = (u8 *)o->sub;
            if (s == 0) {
                v = 0;
            } else {
                v = *(s16 *)(s + 0x9e) * *(s16 *)(s + 0xa6)
                    + (*(s16 *)(s + 0xa8) + *(s16 *)(s + 0xa2));
            }
            st->fl.lo = v;
            s = (u8 *)o->sub;
            if (s == 0) {
                v = 0;
            } else {
                v = *(s16 *)(s + 0x9e) * (*(s16 *)(s + 0xa6) + *(s16 *)(s + 0xa4))
                    + (*(s16 *)(s + 0xa8) + *(s16 *)(s + 0xa2));
            }
            st->fl.mid = v;
            Sound_PlayMenuEffect(1);
            e->f1 = 1;
            bank->cur = slot;
        }
        return 1;
    }
    if (e->f0) {
        if (*e->a == ((u16 *)(r0 + 0x44))[st->b2]) {
            o->f21c = 0;
            Sound_PlayMenuHenseiEffect(0);
            PartyMenu_BeginLinkedWindowHide(o);
            return 0;
        }
        if (Unit_GetEquipmentSlotAbilityLossMask(r0, st->b2) != 0) {
            if (o->sub != 0) {
                o->sub->ba = 0xb;
            }
            o->h212 = 0xcb2a;
            return 2;
        }
        PartyMenu_EquipSelectedBankedItem(o, m);
        return 0;
    }
    o->h212 = 0xffff;
    if (SaveData_GetMenuOptionFlags()->f2 == 0) {
        o->h212 = PartyMenu_SelectItemValidationMessageId(e->c, *e->a);
        if (o->sub != 0) {
            o->sub->ba = 0xb;
        }
        return 2;
    }
    if (o->sub != 0) {
        o->sub->ba = 0xa;
    }
    return 1;
}
