#include "types.h"
#pragma opt_common_subs off
#pragma opt_strength_reduction off
extern struct { u32 pad[1]; u32 f4; } gBattleMenuRetainedChoiceState;
extern u32 Msg_GetString(u32 a, s32 b, s32 c);
extern u32 Unit_BuildAvailableItemList(u32 a, s32 b, u8 *c, s32 d);
extern u32 Unit_GetAvailableItemCount(u32 a, s32 b);
typedef struct {
    u8 pad0[0x7c];
    u32 f7c;
    u8 pad1[0x5b0 - 0x80];
    u32 f5b0;
    u8 pad2[0x7e0 - 0x5b4];
    u32 lo : 8;
} S;
typedef struct {
    u32 f0;
    u8 pad4[0x1a - 4];
    u8 f1a;
    u8 pad1b[0x20 - 0x1b];
    u32 f20;
    u8 pad24[0x2c - 0x24];
    u32 f2c;
    u8 f30;
    u8 f31;
    u8 pad32[0x34 - 0x32];
    u32 f34;
} A;
typedef struct {
    u8 pad : 1;
} Bit;
s32 BattleMenu_BuildAvailableItemChoices(S *self, A *a, u8 *b)
{
    s32 j;
    s32 i;
    u32 r;
    a->f2c = 2;
    a->f30 = 8;
    i = 0;
    a->f31 = 0;
    self->lo = Unit_BuildAvailableItemList(self->f7c, 0x80, (u8 *)self + 0x1c4 + 0x400, (self->f5b0 + 0x81) & 0xff);
    j = i;
    goto cond;
body:
    {
        *(u32 *)(b + i * 4 + 4) = Msg_GetString((u16)(*(u16 *)((u8 *)self + j * 2 + 0x500 + 0xc4) + 0x2f8 + 0x2800), 0, 0);
        *(u16 *)(b + i * 2 + 0x408) = j + 0xa;
        r = Unit_GetAvailableItemCount(self->f7c, *(u16 *)((u8 *)self + j * 2 + 0x500 + 0xc4));
        ((Bit *)(b + 0x10c + 0x400))->pad = 1;
        *(u32 *)(b + i * 4 + 0x204) = r;
        i++;
        j++;
    }
cond:
    if (j < self->lo) goto body;
    a->f0 = 2;
    a->f34 = Msg_GetString((u16)(gBattleMenuRetainedChoiceState.f4 + 0x3b8 + 0x800), 0, 0);
    a->f20 = 0;
    a->f1a = i > 5 ? 5 : i;
    return i;
}
