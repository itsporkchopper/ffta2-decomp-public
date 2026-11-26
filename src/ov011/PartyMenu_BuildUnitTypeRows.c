#include "types.h"

typedef struct {
    u32 w0;
    u16 h4;
    u16 h6;
    u8 b8;
    u8 b9;
    u8 ba;
    u8 bb;
    u32 pct : 8;
    u32 f8 : 1;
    s32 f9 : 1;
    u32 f10 : 1;
    u32 f11 : 1;
    u32 f12 : 1;
    u32 f13 : 1;
    s32 f14 : 1;
    u32 f15 : 1;
    u32 f16 : 1;
    u32 f17 : 1;
    u32 rest : 14;
} Item;

typedef struct {
    u8 pad0[6];
    u8 b6;
} Obj;

typedef struct {
    u8 pad0[0x9e];
    s16 h9e;
} Cur;

typedef struct {
    u8 pad0[0x7c];
    Cur *o;
    u8 pad80[0x1fe - 0x80];
    s16 h1fe;
    u8 pad200[0x214 - 0x200];
    s32 w214;
    Item *p218;
} Self;

typedef struct {
    u16 h0;
    u8 b2;
    u8 b3;
    u8 b4;
    u8 b5;
    u8 b6;
    u8 b7;
    u8 b8;
    u8 b9;
} Ent;

extern Obj *PartyMenu_GetSelectedEntry(Self *);
extern void MI_CpuFill8(void *, s32, s32);
extern s32 Unit_GetDataProperty(Obj *, s32);
extern void Unit_CalculateEquipmentStats(void *, Obj *, s32);
extern s32 Unit_GetProperty(Obj *, s32);
extern void MI_CpuCopy8(s32, void *, s32);
extern s32 func_020b51d4(Obj *);
extern Ent *func_020cb494(s32);
extern s32 UnitData_GetProperty(s32, s32, s32);
extern void *Msg_GetString(u16, s32, s32);
extern s32 Unit_SummarizeAbilityGroupLearning(Obj *, u8, void *);
extern s32 func_ov011_0213bc9c(Obj *);
extern s32 SaveData_GetFlag(void);
extern s32 func_020ef63c(s32, s32, s32, s32, void *, s32, s32);
extern s32 Unit_CalculateDerivedProperty(Obj *, s32, s32);
extern s32 func_020b5110(Obj *);
extern void func_ov011_0213bc34(Self *, s32);
extern void UiList_ConfigureGrid(Cur *, s16, s32, s32);
extern void func_020b3be0(Cur *, s32, s32, s32);

#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_loop_invariants off
s32 PartyMenu_BuildUnitTypeRows(Self *self) {
    Item *it;
    Obj *obj;
    Ent *e;
    s32 i;
    s32 b;
    s32 cnt;
    u8 c;
    s32 a;
    s32 p14;
    s16 buf[9];
    u8 name[10];
    u16 sz[2];
    u32 p10;

    it = self->p218;
    obj = PartyMenu_GetSelectedEntry(self);
    cnt = 0;
    MI_CpuFill8(it, 0, self->h1fe << 4);
    if (Unit_GetDataProperty(obj, 0x8a) != 0) {
        Unit_CalculateEquipmentStats((u8 *)buf, obj, cnt);
        a = (u8)Unit_GetProperty(obj, 5);
        b = (u8)Unit_GetProperty(obj, 4);
        c = (u8)Unit_GetProperty(obj, 6);
        p10 = (u16)Unit_GetProperty(obj, 0x29);
        MI_CpuCopy8(Unit_GetProperty(obj, 0x25), name, 10);
        p14 = func_020b51d4(obj);
        i = 0;
        goto cond;
    body:
        e = func_020cb494(i);
        if (a != UnitData_GetProperty(0, e->b3, 0x5a)) {
            goto next;
        }
        if (e->b4 == 0 && e->b5 == 0) {
        } else {
            if (b != e->b4 && b != e->b5) {
                goto next;
            }
            if (b == 0) {
                goto next;
            }
        }
        it->h4 = e->b3;
        it->w0 = (u32)Msg_GetString(it->h4 + 0x3e8, 0, 0);
        it->f9 = 1;
        it->f12 = 1;
        it->h6 = i + 0xcb2f;
        it->f14 = 0;
        it->f10 = 0;
        if (c == e->b3) {
            it->f9 = 0;
            it->f10 = 1;
        }
        if (e->b6 != 0 && e->b7 != 0) {
            if (Unit_SummarizeAbilityGroupLearning(obj, e->b6, 0) < e->b7) {
                it->f9 = 0;
            }
        }
        if (e->b8 != 0 && e->b9 != 0) {
            if (Unit_SummarizeAbilityGroupLearning(obj, e->b8, 0) < e->b9) {
                it->f9 = 0;
            }
        }
        if (i == 0x34) {
            if (b == 4) {
                it->f9 = 0;
                it->f15 = 1;
            } else if (b == 8) {
                it->f9 = 0;
                it->f16 = 1;
            }
        }
        if (e->h0 != 0) {
            if (SaveData_GetFlag() == 0) {
                it->w0 = (u32)Msg_GetString(0x23c2, 0, 0);
                it->f9 = 0;
                it->f14 = 1;
            }
        }
        if (it->f9) {
            it->f12 = func_ov011_0213bc9c(obj);
            it->f13 = func_020ef63c(b, e->b3, p14, p10, name, 0, -1) != 0;
        }
        if (!it->f14) {
            obj->b6 = e->b3;
            it->b8 = Unit_CalculateDerivedProperty(obj, 0, 0x5d) - buf[4];
            it->b9 = Unit_CalculateDerivedProperty(obj, 0, 0x5e) - buf[5];
            it->ba = Unit_CalculateDerivedProperty(obj, 0, 0x75) - buf[6];
            obj->b6 = c;
        }
        Unit_SummarizeAbilityGroupLearning(obj, (u8)UnitData_GetProperty(0, e->b3, 0x7a), sz);
        if (sz[0] == sz[1]) {
            it->f8 = 1;
        }
        it->f11 = 1;
        it->pct = sz[0] * 100 / sz[1];
        cnt = (u8)(cnt + 1);
        it++;
    next:
        i++;
    cond:
        if (i < 0x42) goto body;
    } else {
        if (func_020b5110(obj) != 0) {
            Unit_CalculateEquipmentStats((u8 *)buf, obj, cnt);
            c = (u8)Unit_GetProperty(obj, 6);
            it->h4 = c;
            it->w0 = (u32)Msg_GetString(it->h4 + 0x3e8, 0, 0);
            it->f9 = 0;
            it->f10 = 1;
            it->h6 = 0xcb91;
            it->f11 = 1;
            Unit_SummarizeAbilityGroupLearning(obj, (u8)UnitData_GetProperty(0, (u8)it->h4, 0x7a), sz);
            if (sz[0] == sz[1]) {
                it->f8 = 1;
            }
            it->pct = sz[0] * 100 / sz[1];
            it++;
            {
                s32 k = 0x34;
                it->h4 = k;
                it->w0 = (u32)Msg_GetString(k + 0x3e8, 0, 0);
            }
            it->f9 = 1;
            it->f10 = 0;
            it->h6 = 0xcb91;
            it->f11 = 1;
            it->f17 = 1;
            obj->b6 = 0x34;
            it->b8 = Unit_CalculateDerivedProperty(obj, 0, 0x5d) - buf[4];
            it->b9 = Unit_CalculateDerivedProperty(obj, 0, 0x5e) - buf[5];
            it->ba = Unit_CalculateDerivedProperty(obj, 0, 0x75) - buf[6];
            cnt = 2;
            obj->b6 = c;
        }
        if (Unit_GetProperty(obj, 4) == 7) {
            it->h4 = Unit_GetProperty(obj, 6);
            it->w0 = (u32)Msg_GetString(it->h4 + 0x3e8, 0, 0);
            it->f9 = 0;
            it->f10 = 1;
            it->h6 = 0xcb91;
            it->f11 = 1;
            Unit_SummarizeAbilityGroupLearning(obj, (u8)UnitData_GetProperty(0, (u8)it->h4, 0x7a), sz);
            if (sz[0] == sz[1]) {
                it->f8 = 1;
            }
            it->pct = sz[0] * 100 / sz[1];
            cnt = 1;
        }
    }
    func_ov011_0213bc34(self, cnt);
    UiList_ConfigureGrid(self->o, self->o->h9e, cnt, 0);
    self->w214 = 0;
    c = (u8)Unit_GetProperty(obj, 6);
    it = self->p218;
    i = 0;
    goto cond2;
body2:
    if (it->h4 == c) {
        self->w214 = i;
        goto done2;
    }
    i++;
    it++;
cond2:
    if (i < cnt) goto body2;
done2:
    func_020b3be0(self->o, 0, self->w214, 1);
    return 0;
}
