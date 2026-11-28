#include "types.h"
extern s32 gBattleMenuCurrentTextRequestEnabled;
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void UiWindow_ReplaceAlternatingTextRequest(s32 a, void *b);
extern void UiWindow_SetCurrentTextRequestEnabled(s32 v);
extern s32 MsgGroup_GetLoadState(s32 a);
extern void Msg_LoadGroup(s32 a, s32 b, s32 c);
extern u32 Unit_GetDataProperty(u32 a, s32 b);
extern u32 Msg_GetString(u32 a, s32 b, s32 c);
extern s32 SaveData_GetFlag(s32 a);
extern void BitArray_Set(u8 *p, s32 i, s32 v);
extern u32 Unit_GetProperty(u32 a, s32 b);
extern s32 Unit_CountAbilityRows(u32 a, void *w);
extern void BattleMenu_DisableEntry(void *self, s32 i);
extern s32 Unit_HasResettableType(u32 a);
extern s32 Unit_HasFixedLoadoutAbilityGroup(u32 a);
extern s32 Unit_GetEquippedItemAbilityGroupMask(u32 a);
extern s32 Unit_PassesEquippedItemAbilityGroupAvailabilityGate(u32 a);
extern s32 Unit_TestFlagSafe(u32 a, s32 b);
typedef struct {
    u8 pad0[0x7c];
    u32 f7c;
    u8 pad1[0x7d4 - 0x80];
    u8 f7d4[3];
} S;
typedef struct {
    u32 f0;
    u8 pad4[0x1a - 4];
    u8 f1a;
    u8 pad1b[0x20 - 0x1b];
    u32 f20;
    u8 pad24[0x34 - 0x24];
    u32 f34;
} A;
typedef struct {
    u32 b0 : 8;
    u32 b1 : 8;
    u32 b2 : 8;
    u32 f24 : 1;
    u32 f25 : 1;
} W;
static inline s32 nz(u32 v)
{
    switch (v) { default: return 1; case 0: return 0; }
}
s32 BattleMenu_BuildAbilityGroupChoices(S *self, A *a, u8 *b)
{
    u8 buf[12];
    W w;
    u32 v;
    s32 n = 0;
    MI_CpuFill8(buf, 0, 12);
    UiWindow_ReplaceAlternatingTextRequest(n, buf);
    UiWindow_SetCurrentTextRequestEnabled(n);
    gBattleMenuCurrentTextRequestEnabled = n;
    MI_CpuFill8(&w, n, 4);
    w.f24 = 1;
    w.f25 = 0;
    w.b1 = 3;
    if (MsgGroup_GetLoadState(0x2f) == 0) {
        self->f7d4[0] = 0x2f;
        Msg_LoadGroup(5, 0x2f, 1);
    }
    if (MsgGroup_GetLoadState(0x1e) == 0) {
        self->f7d4[1] = 0x1e;
        Msg_LoadGroup(5, 0x1e, 1);
    }
    if (MsgGroup_GetLoadState(0x1f) == 0) {
        self->f7d4[2] = 0x1f;
        Msg_LoadGroup(5, 0x1f, 1);
    }
    if (Unit_GetDataProperty(self->f7c, 0x8f) == 0) {
        *(u32 *)(b + 4) = Msg_GetString(0xed7, 0, 0);
        *(u16 *)(b + 0x408) = 5;
        if (SaveData_GetFlag(0x33) != 0) BitArray_Set((u8 *)self + 0x3c4 + 0x400, 0, 1);
        n++;
    }
    v = Unit_GetProperty(self->f7c, 0xa) & 0xff;
    if (v != 0) {
        *(u32 *)(b + n * 4 + 4) = Msg_GetString((u16)(v + 0x7d0), 0, 0);
        *(u16 *)(b + n * 2 + 0x408) = 6;
        w.b0 = v;
        if (Unit_CountAbilityRows(self->f7c, &w) == 0) BattleMenu_DisableEntry(self, n);
        n++;
    }
    v = Unit_GetProperty(self->f7c, 0xb) & 0xff;
    if (v != 0) {
        *(u32 *)(b + n * 4 + 4) = Msg_GetString((u16)(v + 0x7d0), 0, 0);
        *(u16 *)(b + n * 2 + 0x408) = 7;
        w.b0 = v;
        if (Unit_CountAbilityRows(self->f7c, &w) == 0) BattleMenu_DisableEntry(self, n);
        if (Unit_HasResettableType(self->f7c) != 0) BattleMenu_DisableEntry(self, n);
        n++;
    }
    if (Unit_HasFixedLoadoutAbilityGroup(self->f7c) != 0) {
        *(u32 *)(b + n * 4 + 4) = Msg_GetString(0x826, 0, 0);
        *(u16 *)(b + n * 2 + 0x408) = 8;
        w.b0 = 0x56;
        if (Unit_CountAbilityRows(self->f7c, &w) == 0) BattleMenu_DisableEntry(self, n);
        n++;
    }
    if (nz(Unit_GetEquippedItemAbilityGroupMask(self->f7c))) {
        *(u32 *)(b + n * 4 + 4) = Msg_GetString(0x828, 0, 0);
        *(u16 *)(b + n * 2 + 0x408) = 9;
        if (Unit_PassesEquippedItemAbilityGroupAvailabilityGate(self->f7c) == 0) BattleMenu_DisableEntry(self, n);
        if (Unit_TestFlagSafe(self->f7c, 0x21) != 0) BattleMenu_DisableEntry(self, n);
        n++;
    }
    a->f34 = Msg_GetString(0x2336, 0, 0);
    a->f0 = 2;
    a->f20 = 0;
    a->f1a = n;
    return n;
}
