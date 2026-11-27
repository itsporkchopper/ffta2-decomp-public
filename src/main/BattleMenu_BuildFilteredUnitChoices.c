#include "types.h"
extern struct { u32 pad[1]; u32 f4; } gBattleMenuRetainedChoiceState;
extern u32 Msg_GetString(u32 a, s32 b, s32 c);
extern u32 UnitList_CollectUnits(s32 a, s32 b, u8 *c, s32 d);
extern u32 Unit_GetProperty(u32 a, s32 b);
extern void BitArray_Set(u8 *p, s32 i, s32 v);
extern s32 Unit_IsTileTraversable(u32 a, s32 b, s32 c);
extern u32 *SaveData_GetSecondaryBlockThunk(void);
extern void BattleMenu_DisableEntry(void *self, s32 i);
typedef struct {
    u8 pad0[0x7c];
    u32 f7c;
    u8 pad1[0x5c4 - 0x80];
    u32 f5c4[4];
    u8 pad2[0x7e0 - 0x5d4];
    u32 lo : 8;
    u32 id : 7;
    u32 x15 : 1;
    u32 a : 4;
    u32 b : 4;
    u32 c : 4;
    u32 x28 : 1;
    u32 d : 1;
    u32 x30 : 1;
    u32 e : 1;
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
static inline s32 chk(u32 h, s32 m)
{
    return (Unit_GetProperty(h, 8) & m) != 0;
}
#pragma opt_strength_reduction off
s32 BattleMenu_BuildFilteredUnitChoices(S *self, A *a, u8 *b)
{
    s32 i;
    s32 j;
    self->e = 1;
    j = 0;
    self->lo = UnitList_CollectUnits(2, j, (u8 *)self + 0x1c4 + 0x400, 0xc);
    i = j;
    goto cond;
body:
    {
        u32 h;
        s32 f;
        *(u32 *)(b + j * 4 + 4) = Msg_GetString((u16)Unit_GetProperty(self->f5c4[i], 9), 0, 0);
        *(u16 *)(b + j * 2 + 0x408) = j + 0xa;
        h = self->f7c;
        f = 1;
        if (!chk(h, 1)) {
            if (!chk(h, 4)) f = 0;
        }
        if (f) BitArray_Set((u8 *)self + 0x3c4 + 0x400, j, 1);
        if (Unit_IsTileTraversable(self->f5c4[j], (s8)(u8)self->b, (s8)(u8)self->c) == 0) {
            BitArray_Set((u8 *)self + 0x3c4 + 0x400, j, 1);
        } else if (((*SaveData_GetSecondaryBlockThunk() << 23) >> 31) != 0) {
            BattleMenu_DisableEntry(self, j);
        }
        j++;
        i++;
    }
cond:
    if (i < self->lo) goto body;
    a->f0 = 2;
    a->f34 = Msg_GetString((u16)(gBattleMenuRetainedChoiceState.f4 + 0x3b8 + 0x800), 0, 0);
    a->f20 = 0;
    a->f1a = j > 5 ? 5 : j;
    return j;
}
