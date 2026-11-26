#include "types.h"

typedef struct {
    u32 w0;
    u16 h4;
    u16 h6;
    u32 id : 16;
    u32 pct : 8;
    u32 f24 : 1;
    u32 f25 : 1;
    u32 f26 : 1;
    u32 f27 : 1;
    u32 rest : 4;
} Item;

typedef struct {
    u8 pad0[4];
    u8 fl4 : 1;
} Ent;

typedef struct {
    u8 pad0[0x9e];
    s16 h9e;
    u8 pad9f[0xa2 - 0xa0];
    s16 ha2;
    s16 ha4;
    s16 ha6;
    s16 ha8;
} Obj;

typedef struct {
    u8 pad0[0x1c];
    s16 h1c;
    u16 pad1e;
    u16 h20;
    u16 h22;
    u8 x24[0x7c - 0x24];
    Obj *o;
    u8 *p80;
    u8 *p84;
    u8 x88[0x1fe - 0x88];
    s16 h1fe;
    u8 pad200[8];
    u32 w208;
    u8 pad20c[8];
    s32 w214;
    Item *p218;
    u32 w21c;
} Self;

extern void *PartyMenu_GetSelectedEntry(Self *);
extern s32 func_ov011_021346bc(Self *, s32);
extern void func_ov011_02134b48(Self *, s32);
extern void func_ov011_02134c28(Self *);
extern void func_ov011_0213af98(Item *, s32);
extern s32 Unit_GetProperty(void *, s32);
extern s32 func_020bc1e8(void *);
extern void *Msg_GetString(u16, s32, s32);
extern s32 Unit_SummarizeAbilityGroupLearning(void *, u8, u16 *);
extern Ent *func_020cb02c(s32);
extern void AbilityGroup_CopyUnitMask(void *, void *);
extern s32 BitArray_Test(void *, s32);
extern void UiList_ConfigureGrid(Obj *, s16, s32, s32);
extern void func_020b3be0(Obj *, s32, s32, s32);
extern void UiTextPanel_SetNormalBrightnessById(s32, s32);
extern s32 ItemInfo_GetDetailView(void);
extern void ItemInfo_ShowAbilityCategory(u32);
extern void ItemInfo_SetAbilityCategory(u32);
extern u8 *UiElement_FindById(void *, s32);
extern void UiText_SetString(void *, void *, s32);
extern s32 func_020e0ea0(s32);
extern void UiObj_SetRect(void *, s16, s16, u16, u16);
extern void UiList_RebuildHitRects(Obj *, void *, s32, s32);

#pragma opt_lifetimes off
#pragma opt_propagation off
s32 PartyMenu_BuildAbilityGroupRows(Self *self) {
    Item *it;
    Ent *e;
    s32 i;
    s32 cnt;
    s32 start;
    s32 id;
    void *obj;
    s32 hasX;
    u32 a4;
    u32 c;
    u16 sz[2];
    u8 tmp[8];
    s32 r;

    obj = PartyMenu_GetSelectedEntry(self);
    cnt = 0;
    start = 0;
    {
        s16 n = 0x20;
        s16 m = 0xc;
        self->h1fe = n;
        func_ov011_021346bc(self, n * m);
    }
    func_ov011_02134b48(self, 1);
    func_ov011_02134c28(self);
    *(u16 *)(self->p84 + 0x600) = 5;
    it = self->p218;
    a4 = (u8)Unit_GetProperty(obj, 5);
    id = (u8)Unit_GetProperty(obj, 0xa);
    hasX = func_020bc1e8(obj);

    it[0].id = 0;
    it[0].w0 = (u32)Msg_GetString(0x23d8, 0, 0);
    it[0].f26 = 0;
    it[0].f24 = 0;
    it[0].f25 = 0;
    it[1].id = id;
    it[1].w0 = (u32)Msg_GetString(it[1].id + 0x7d0, 0, 0);
    it[1].f25 = 0;
    it[1].f26 = 1;
    it[1].f27 = 1;
    Unit_SummarizeAbilityGroupLearning(obj, (u8)it[1].id, sz);
    {
        u16 t6 = sz[1];
        it[1].h4 = sz[0];
        it[1].h6 = t6;
    }
    if (it[1].h4 == it[1].h6) {
        it[1].f24 = 1;
    }
    it[1].pct = it[1].h4 * 100 / it[1].h6;
    it += 2;
    cnt = (u8)(cnt + 2);
    start = (u8)(start + 2);
    if (hasX != 0) {
        it->id = 0x56;
        it->w0 = (u32)Msg_GetString(it->id + 0x7d0, 0, 0);
        it->f26 = 0;
        it->f25 = 0;
        it->f27 = 1;
        Unit_SummarizeAbilityGroupLearning(obj, (u8)it->id, sz);
        {
            u16 t6 = sz[1];
            it->h4 = sz[0];
            it->h6 = t6;
        }
        if (it->h4 == it->h6) {
            it->f24 = 1;
        }
        it->pct = it->h4 * 100 / it->h6;
        it++;
        cnt = (u8)(cnt + 1);
        start = (u8)(start + 1);
    }
    i = 1;
    goto cond;
body:
    {
        if (cnt >= self->h1fe - start) {
            goto done;
        }
        if (i == 0x58 || i == id) {
            goto next;
        }
        if (i == 0x56 && hasX != 0) {
            goto next;
        }
        e = func_020cb02c(i);
        AbilityGroup_CopyUnitMask((u8 *)e + 4, tmp);
        if (BitArray_Test(tmp, a4) == 0 && !e->fl4) {
            goto next;
        }
        r = Unit_SummarizeAbilityGroupLearning(obj, (u8)i, sz);
        if (i != id) {
            if (!e->fl4 && r == 0) {
                goto next;
            }
        }
        it->id = i;
        it->w0 = (u32)Msg_GetString(it->id + 0x7d0, 0, 0);
        {
            u16 t4 = sz[0];
            u16 t6 = sz[1];
            it->h4 = t4;
            it->h6 = t6;
        }
        it->f26 = 1;
        if (i == 0x56) {
            it->f26 = 0;
        }
        if (i != id) {
            it->f25 = 1;
        }
        if (it->h4 == it->h6) {
            it->f24 = 1;
        }
        it->pct = it->h4 * 100 / it->h6;
        it++;
        cnt = (u8)(cnt + 1);
    next:
        i++;
    }
cond:
    if (i < 0x60) goto body;
done:
    func_ov011_0213af98(self->p218 + start, cnt - start);
    UiList_ConfigureGrid(self->o, self->o->h9e, cnt, 0);
    self->w214 = 0;
    it = self->p218;
    if ((u8)Unit_GetProperty(obj, 0xb) != 0) {
        it->f25 = 1;
    }
    i = 0;
    goto cond2;
body2:
    if (it->id == self->w208) {
        self->w214 = i;
        goto done2;
    }
    i++;
    it++;
cond2:
    if (i < cnt) goto body2;
done2:
    func_020b3be0(self->o, 0, self->w214, 0);
    if (self->w214 == 0) {
        UiTextPanel_SetNormalBrightnessById(0x24, 0);
    }
    {
        Obj *o = self->o;
        s32 idx;
        it = self->p218;
        if (o == 0) {
            idx = 0;
        } else {
            idx = o->h9e * (o->ha6 + o->ha4) + (o->ha8 + o->ha2);
        }
        c = (u16)(u16)it[idx].id;
    }
    {
        s32 x = ItemInfo_GetDetailView();
        if (x != 4) {
            ItemInfo_ShowAbilityCategory(c);
        } else if (x == 4) {
            ItemInfo_SetAbilityCategory(c);
        }
    }
    {
        u8 *p = UiElement_FindById(self->x24, 0x10);
        UiText_SetString(p, Msg_GetString((u8)Unit_GetProperty(obj, 0xb) + 0x7d0, 0, 0), 0);
    }
    {
        u16 h22 = self->h22;
        s16 y = func_020e0ea0(0) - h22 - 1;
        UiObj_SetRect(self, self->h1c, y, self->h20, h22);
    }
    UiList_RebuildHitRects(self->o, self->x88, 0xffff, 0);
    self->w21c |= 0x200000;
    return 0;
}
