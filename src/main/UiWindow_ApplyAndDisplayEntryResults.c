#include "types.h"
typedef struct O O;
typedef struct { u16 h; u8 b2; u8 b3; } E;
typedef struct { u8 b0; u8 b1; u8 b2; u8 b3; } C;
typedef struct { u16 h2; u8 b4; u8 pad; } A;
struct O {
    u8 pad0[0x84]; u16 h84; u8 b86; u8 pad87; E e[3]; u16 h94[0]; u8 pad94[8];
    u16 h9c; u16 h9e; u8 ba0; u8 ba1; A a[4]; u8 pad_b2[0];
    s16 hb2[4]; u8 bba[4]; u8 padbe[2]; u32 fc0; C c[4]; u8 pad_d4[0];
    O *fd4;
    s32 fd8_0 : 1; s32 fd8_1 : 1; s32 fd8_2 : 1; s32 fd8_3 : 1; s32 fd8_r : 28;
};
typedef struct { u32 f0; u16 h[8]; s32 a : 1; s32 b : 1; s32 rest : 30; u8 b18; } L;
typedef struct { u8 pad[8]; u32 f8; s16 hc; s16 he; u16 h10; u8 pad12[10]; u32 f1c; } X;
typedef struct { u16 h0, h2, h4, h6, h8, ha; } T;
extern T gUiWindowEntryResultCounterElementIds[];
extern u32 (gTextEntryDetailSubstitutionValue);
extern u16 (gTextSubstitutionToken17MessageId);
extern u32 MenuWidget_BuildEntryGroupSummary(u32 a, L *b);
extern void MenuWidget_GetEntryResultValues(u32 a, void *b, s32 c);
extern u32 UiWindow_ApplyEntryResultBonus(u32 a, u32 b);
extern void SaveData_AdjustBoundedIntCounter(u32 a);
extern void *Mem_AllocFromHeap(u32 a, s32 b, u32 c, u32 d);
extern void Inventory_AdjustQuantity(u32 a, s32 b);
extern u32 ItemIcon_CopyTextureAndGetPaletteIndex(void *a, u32 b);
extern X *UiElement_FindById(void *a, s32 b);
extern void UiText_SetMessage(void *a, u32 b, s32 c);
extern s32 Msg_MeasureMaxLineWidth(u32 a, u32 b);
extern void UiList_ConfigureGrid(void *a, s32 b, u32 c, u32 d);
extern void UiNumber_SetValue(void *a, u32 b, u32 c);
extern void SaveData_AdjustChargeAmountClamped(u32 a);
extern u32 AbilityProgress_GetDisplayValue(u32 a);
extern u32 UnitRoster_EvaluateEquipmentLearningProgress(u32 a, u32 b);
extern void UiElement_SetVisibleWithChildren(void *a, u8 b);
extern u32 SaveData_AdjustSelectedByteCounter(u32 a, u32 b);
extern void UiElement_SetImageListPaletteIndex(void *a, u32 b);
extern void MI_CpuFill8(void *a, u32 b, u32 c);
extern void MenuGraphics_SetEntryResultCounterChanges(void *a);
#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_lifetimes off
#pragma opt_common_subs off
#pragma opt_loop_invariants off
void UiWindow_ApplyAndDisplayEntryResults(O *o)
{
    L l;
    u8 buf[4];
    s32 i;
    signed long i2;
    u8 one;
    E *eb;
    void *n;
    X *xx;
    u32 off;
    void *x;
    s32 k;
    E *q;
    T *t;
    u32 u;
    C *cc;
    u32 mode;
    u32 flag;
    s32 hh;
    MenuWidget_BuildEntryGroupSummary(o->h84, &l);
    MenuWidget_GetEntryResultValues(o->h84, &o->h9c, l.b18 == 3);
    ((volatile O *)o)->b86 = 0;
    ((volatile O *)o)->fd8_1 = 0;
    if (o->h9c != 0) {
        E *e0;
        if (!o->fd8_2) o->h9c = UiWindow_ApplyEntryResultBonus(o->h9c, 0);
        gTextEntryDetailSubstitutionValue = o->h9c;
        e0 = o->e;
        off = o->b86 << 2;
        q = &e0[o->b86];
        *(u16 *)((u8 *)e0 + off) = 0xaffa;
        q->b2 = 0;
        q->b3 = 0xff;
        o->b86++;
        SaveData_AdjustBoundedIntCounter(o->h9c);
        o->fd8_1 = 1;
    }
    k = o->ba1 << 7;
    n = (void *)(o->fc0 = (u32)Mem_AllocFromHeap(5, k >= 0 ? k : -k, 5, 0));
    i = 0;
    goto c1;
b1:
    {
    u32 hv;
    hv = o->a[i].h2 + 0x2f8;
    off = o->b86 << 2;
    q = &eb[o->b86];
    hv += 0x2800;
    *(u16 *)((u8 *)eb + off) = hv;
    }
    q->b2 = one;
    q->b3 = o->a[i].b4;
    o->b86++;
    Inventory_AdjustQuantity(o->a[i].h2, (s8)o->a[i].b4);
    o->bba[i] = ItemIcon_CopyTextureAndGetPaletteIndex(n, o->a[i].h2);
    n = (u8 *)n + 0x80;
    i++;
c1:
    eb = o->e;
    one = 1;
    if (i < o->ba1) goto b1;
    gTextSubstitutionToken17MessageId = o->h84 + 0x770 + 0x1000;
    xx = UiElement_FindById((u8 *)o + 0x24, 0x4a);
    UiText_SetMessage(xx, 0xaff8, 0);
    u = Msg_MeasureMaxLineWidth(0xaff8, xx->f1c);
    u = xx->h10 - u;
    xx->hc = ((s32)u) / 2 + xx->hc;
    UiText_SetMessage(UiElement_FindById((u8 *)o + 0x24, 0x49), 0x42a5, 0);
    UiList_ConfigureGrid(o->fd4, ((s16 *)o->fd4)[0x9e / 2], o->b86, 0);
    UiText_SetMessage(UiElement_FindById((u8 *)o + 0x24, 0x41), 0x42a6, 0);
    x = UiElement_FindById((u8 *)o + 0x24, 0x2e);
    if (!o->fd8_2) o->ba0 = UiWindow_ApplyEntryResultBonus(o->ba0, 2);
    UiNumber_SetValue(x, 0, o->ba0);
    SaveData_AdjustChargeAmountClamped(o->ba0);
    UiText_SetMessage(UiElement_FindById((u8 *)o + 0x24, 0x42), 0x42a7, 0);
    x = UiElement_FindById((u8 *)o + 0x24, 0x31);
    if (!o->fd8_2) o->h9e = UiWindow_ApplyEntryResultBonus(o->h9e, 1);
    UiNumber_SetValue(x, 0, AbilityProgress_GetDisplayValue(o->h9e));
    o->fd8_0 = UnitRoster_EvaluateEquipmentLearningProgress(o->h9e, 0);
    UiElement_SetVisibleWithChildren(UiElement_FindById((u8 *)o + 0x24, 0x61), 0);
    i2 = 0;
    goto c2;
b2:
    cc = &o->c[i2];
    cc->b2 = 4;
    hh = o->hb2[i2];
    t = &gUiWindowEntryResultCounterElementIds[i2];
    if (hh == 0) {
        mode = 3;
        flag = 0;
    } else {
        mode = 4;
        flag = 1;
        if (SaveData_AdjustSelectedByteCounter(i2 & 0xff, hh) != 0) cc->b2 = 0;
    }
    x = UiElement_FindById((u8 *)o + 0x24, t->h0);
    UiElement_SetVisibleWithChildren(x, flag);
    if (flag != 0) UiNumber_SetValue(x, 0, o->hb2[i2]);
    UiElement_SetImageListPaletteIndex(x, mode);
    UiElement_SetVisibleWithChildren(UiElement_FindById((u8 *)o + 0x24, t->h2), flag);
    if (o->hb2[i2] > 0) {
        xx = UiElement_FindById((u8 *)o + 0x24, t->h6);
        xx->f8 &= ~0x400000;
        xx = UiElement_FindById((u8 *)o + 0x24, t->h4);
        if (cc->b2 == 4) xx->f8 &= ~0x400000;
        cc->b0 = xx->hc;
        cc->b1 = xx->he;
        xx = UiElement_FindById((u8 *)o + 0x24, t->ha);
    } else {
        xx = UiElement_FindById((u8 *)o + 0x24, t->h4);
        xx->f8 &= ~0x400000;
        xx = UiElement_FindById((u8 *)o + 0x24, t->h6);
        if (cc->b2 == 4) xx->f8 &= ~0x400000;
        cc->b0 = xx->hc;
        cc->b1 = xx->he;
        xx = UiElement_FindById((u8 *)o + 0x24, t->h8);
    }
    xx->f8 &= ~0x400000;
    i2++;
c2:
    if (i2 < 4) goto b2;
    MI_CpuFill8(buf, 0, 4);
    buf[0] = o->hb2[0];
    buf[1] = o->hb2[1];
    buf[2] = o->hb2[2];
    buf[3] = o->hb2[3];
    MenuGraphics_SetEntryResultCounterChanges(buf);
}
