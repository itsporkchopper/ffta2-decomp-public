#include "types.h"
extern struct { u32 pad[1]; u32 f4; } gBattleMenuRetainedChoiceState;
extern u32 Msg_GetString(u32 a, s32 b, s32 c);
extern s32 Battle_CountUnitsByDataGroup(u32 a, s32 b);
extern void BattleMenu_DisableEntry(void *self, s32 i);
typedef struct {
    u32 f0;
    u8 pad4[0x1a - 4];
    u8 f1a;
    u8 pad1b[5];
    u32 f20;
    u8 pad24[0x34 - 0x24];
    u32 f34;
} A;
#pragma opt_strength_reduction off
s32 BattleMenu_BuildUnitDataGroupChoices(u8 *self, A *a, u8 *b)
{
    s32 j;
    s32 i;
    i = 0;
    j = 1;
    goto cond;
body:
    {
        *(u32 *)(b + i * 4 + 4) = Msg_GetString((u16)(i + 0x384 + 0x2000), 0, 0);
        *(u16 *)(b + i * 2 + 0x408) = j + 0xa;
        if (Battle_CountUnitsByDataGroup(j & 0xff, 0) == 0) BattleMenu_DisableEntry(self, i);
        i++;
        j++;
    }
cond:
    if (j <= 7) goto body;
    a->f0 = 2;
    a->f34 = Msg_GetString((u16)(gBattleMenuRetainedChoiceState.f4 + 0x3b8 + 0x800), 0, 0);
    a->f20 = 0;
    a->f1a = i > 5 ? 5 : i;
    return i;
}
