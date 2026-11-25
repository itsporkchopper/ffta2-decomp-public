#include "types.h"

typedef struct {
    u32 w0;
    u32 w4;
    u32 w8;
} Msg;

typedef struct {
    u32 w0;
    u16 h4;
    u16 h6;
    u32 id : 16;
    u32 pct : 8;
    u32 f24 : 1;
    s32 f25 : 1;
    u32 rest : 6;
} Item;

typedef struct {
    u8 pad0[0xb9];
    s8 b9;
} Obj;

typedef struct {
    u8 pad0[0x24];
    u8 x24[0x7c - 0x24];
    Obj *o;
    u8 pad80[0x218 - 0x80];
    Item *p218;
} Self;

extern u8 *PartyMenu_GetSelectedEntry(Self *);
extern void func_ov011_02134638(Self *);
extern u8 *UiElement_FindById(void *, s32);
extern void *Msg_GetString(u16, s32, s32);
extern void UiText_SetString(void *, void *, s32);
extern void ItemInfo_RequestRefresh(void);
extern void Sound_PlayMenuHenseiEffect(s32);

s32 PartyMenu_ApplyAbilityGroupSelection(Self *self, Msg *msg) {
    Item *it = &self->p218[msg->w8];
    u8 *p;
    if (self->o != 0) {
        self->o->b9 = -1;
    }
    if (!it->f25) {
        return 1;
    }
    PartyMenu_GetSelectedEntry(self)[0xf] = it->id;
    p = UiElement_FindById(self->x24, 0x10);
    UiText_SetString(p, Msg_GetString(it->id + 0x7d0, 0, 0), 0);
    ItemInfo_RequestRefresh();
    Sound_PlayMenuHenseiEffect(0);
    func_ov011_02134638(self);
    return 0;
}
