#include "types.h"
extern struct { u32 pad[1]; u32 f4; } gBattleMenuRetainedChoiceState;
extern u32 Msg_GetString(u32 a, s32 b, s32 c);
extern u32 Unit_BuildAvailableItemList(u32 a, s32 b, s32 c, s32 d);
extern void BattleMenu_DisableEntry(void *self, s32 i);
typedef struct {
    u8 pad0[0x7c];
    u32 f7c;
    u8 pad1[0x7e0 - 0x80];
    u32 lo : 8;
} S;
typedef struct {
    u32 f0;
    u8 pad4[0x1a - 4];
    u8 f1a;
    u8 pad1b[5];
    u32 f20;
    u8 pad24[0x34 - 0x24];
    u32 f34;
} A;
typedef struct {
    u8 pad[4];
    u32 w[0x100];
    u16 h[4];
} B;
#pragma opt_strength_reduction off
s32 BattleMenu_BuildItemCategoryChoices(S *self, A *a, u8 *b)
{
    s32 j;
    s32 i;
    i = 0;
    j = i;
    goto cond;
body:
    {
        *(u32 *)(b + i * 4 + 4) = Msg_GetString((u16)(j + 0x93 + 0x2300), 0, 0);
        *(u16 *)(b + i * 2 + 0x408) = j + 0xa;
        self->lo = Unit_BuildAvailableItemList(self->f7c, 0x80, 0, (j + 0x81) & 0xff);
        if (self->lo == 0) BattleMenu_DisableEntry(self, i);
        i++;
        j++;
    }
cond:
    if (j < 6) goto body;
    a->f0 = 2;
    a->f34 = Msg_GetString((u16)(gBattleMenuRetainedChoiceState.f4 + 0x3b8 + 0x800), 0, 0);
    a->f20 = 0;
    a->f1a = i > 5 ? 5 : i;
    return i;
}
