#include "types.h"
extern s32 gBattleMenuCurrentTextRequestEnabled;
extern struct { u16 h; u16 p; } gBattleMenuFirstRememberedChoiceValue[];
extern struct { u8 b; u8 p[3]; } gBattleMenuFirstRememberedChoiceDisplayRow[];
extern u32 Msg_GetString(u32 a, s32 b, s32 c);
extern void Unit_GetTilePosition(u32 a, u8 *b, u8 *c);
extern s32 SaveData_GetTileFlagsAtPosition(u32 a, u32 b);
extern s32 SaveData_GetTileFlagGridPrefixByte(s32 a);
extern s32 Unit_CanResetMappedTypeAtCurrentTile(u32 a);
extern s32 Unit_IsType34WithAllowedAdjacentTypeRange5CTo61Target(u32 a);
extern s32 Unit_TestFlagSafe(u32 a, s32 b);
extern s32 SaveData_GetFlag(s32 a);
extern s32 BitArray_Test(u8 *p, s32 i);
extern void BitArray_Set(u8 *p, s32 i, s32 v);
extern void BattleMenu_DisableEntry(void *self, s32 i);
typedef struct {
    u8 pad0[0x7c];
    u32 f7c;
    u32 f80;
    u8 pad1[0x5ac - 0x84];
    u32 f5ac;
    u8 pad2[0x7e0 - 0x5b0];
    u32 lo : 8;
    u32 id : 7;
    u32 x15 : 1;
    u32 a : 4;
    u32 x20 : 9;
    u32 d : 1;
} S;
typedef struct {
    u32 f0;
    u8 pad4[0x1a - 4];
    u8 f1a;
    u8 pad1b[0x20 - 0x1b];
    u32 f20;
} A;
static inline s32 either(u32 h, s32 x, s32 y)
{
    if (Unit_TestFlagSafe(h, x) != 0 || Unit_TestFlagSafe(h, y) != 0) return 1;
    return 0;
}
s32 BattleMenu_BuildRootChoiceEntries(S *self, A *a, u8 *b)
{
    s32 m;
    s32 k;
    u8 r4;
    u8 pr1 = 0;
    u32 h;
    u8 pr0 = 0;
    s32 n = 0;
    s32 r6 = 0;
    gBattleMenuCurrentTextRequestEnabled = 0;
    if (self->f80 != 0) {
        s32 r;
        s32 v;
        Unit_GetTilePosition(self->f7c, &pr1, &pr0);
        r4 = (SaveData_GetTileFlagsAtPosition(pr1, pr0) >> 3) & 0xf;
        if (Unit_CanResetMappedTypeAtCurrentTile(self->f7c) != 0) {
            r4 = 0xd;
        } else if (Unit_IsType34WithAllowedAdjacentTypeRange5CTo61Target(self->f7c) != 0) {
            r4 = 0xe;
        }
        if (r4 != 0) {
            self->a = r4;
            *(u32 *)(b + 4) = Msg_GetString((u16)(r4 + 0x4d + 0x2300), 0, 0);
            *(u16 *)(b + 0x408) = 1;
            r6 = 1;
        } else {
            r = (u8)(SaveData_GetTileFlagsAtPosition(pr1, pr0) & 7);
            if (r != 0) {
                self->a = r;
                v = SaveData_GetTileFlagGridPrefixByte(r);
                self->d = 1;
                *(u32 *)(b + 4) = Msg_GetString((u16)(v + 0x35c + 0x2000), 0, 0);
                *(u16 *)(b + 0x408) = 1;
                r6 = 1;
            }
        }
        if (r6 != 0) {
            if (Unit_TestFlagSafe(self->f7c, 0xb) != 0 || Unit_TestFlagSafe(self->f7c, 0x20) != 0 || Unit_TestFlagSafe(self->f7c, 0xe) != 0) BattleMenu_DisableEntry(self, 0);
            if ((self->f5ac & 1) == 0) BitArray_Set((u8 *)self + 0x3c4 + 0x400, 0, 1);
            n++;
        }
    }
    *(u32 *)(b + n * 4 + 4) = Msg_GetString(0x2335, 0, 0);
    *(u16 *)(b + n * 2 + 0x408) = 2;
    if ((self->f5ac & 2) == 0) BitArray_Set((u8 *)self + 0x3c4 + 0x400, n, 1);
    h = self->f7c;
    if (either(h, 0x1f, 0x46) != 0) BattleMenu_DisableEntry(self, n);
    *(u32 *)(b + (n + 1) * 4 + 4) = Msg_GetString(0x2336, 0, 0);
    *(u16 *)(b + (n + 1) * 2 + 0x408) = 3;
    if ((self->f5ac & 1) == 0) BitArray_Set((u8 *)self + 0x3c4 + 0x400, n + 1, 1);
    if (SaveData_GetFlag(0x32) != 0) BitArray_Set((u8 *)self + 0x3c4 + 0x400, n + 1, 1);
    if (Unit_TestFlagSafe(self->f7c, 0xb) != 0 || Unit_TestFlagSafe(self->f7c, 0x20) != 0) BattleMenu_DisableEntry(self, n + 1);
    *(u32 *)(b + (n + 2) * 4 + 4) = Msg_GetString(0x2337, 0, 0);
    *(u16 *)(b + (n + 2) * 2 + 0x408) = 4;
    if (SaveData_GetFlag(0x33) != 0) BitArray_Set((u8 *)self + 0x3c4 + 0x400, n + 2, 1);
    if (SaveData_GetFlag(0x32) != 0 && (self->f5ac & 2) != 0) BitArray_Set((u8 *)self + 0x3c4 + 0x400, n + 2, 1);
    a->f0 = (n + 3) == 4;
    a->f20 = 2;
    a->f1a = n + 3;
    if (gBattleMenuFirstRememberedChoiceValue[self->id].h == 0) {
        gBattleMenuFirstRememberedChoiceValue[self->id].h = 2;
        gBattleMenuFirstRememberedChoiceDisplayRow[self->id].b = 0;
    }
    k = 0;
    goto cond;
body:
    if (n + 3 == 4 && k == 0) goto next;
    if (BitArray_Test((u8 *)self + 0x3c4 + 0x400, k) != 0) goto next;
    gBattleMenuFirstRememberedChoiceValue[self->id].h = *(u16 *)(b + k * 2 + 0x408);
    gBattleMenuFirstRememberedChoiceDisplayRow[self->id].b = 0;
    goto done;
next:
    k++;
cond:
    if (k < n + 3) goto body;
done:
    return n + 3;
}
