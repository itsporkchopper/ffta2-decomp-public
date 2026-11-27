#include "types.h"

typedef struct {
    u8 pad0[0x84];
    u32 f84;
    u8 pad1[0x5c4 - 0x88];
    struct { u16 v; u16 pad; u32 pad2; } t[8];
    u8 pad2[0x7e0 - 0x5c4 - 64];
    u32 b0 : 8;
    u32 state : 7;
    u32 b15 : 16;
    u32 f31 : 1;
} S;

extern u32 gBattleMenuChoiceResult[4];
extern u16 gBattleMenuRetainedChoiceState;
extern s32 Obj_GetSelectedItemById(u32 h);
extern void BattleMenu_SetHelpTextRequest(S *s, s32 a, s32 b);
extern void Text_SetPrimaryArgument(u32 a);

void BattleMenu_UpdateSelectedChoiceText(S *s)
{
    s32 a = Obj_GetSelectedItemById(s->f84);
    if (s->f31 != 0) {
        gBattleMenuChoiceResult[3] = *(u32 *)((u8 *)s + 0x5c4 + (a - 10) * 4);
    }
    switch (s->state) {
    case 1:
        if (a == 5) {
            BattleMenu_SetHelpTextRequest(s, 0, 0x31f);
        } else {
            BattleMenu_SetHelpTextRequest(s, 0, 0);
        }
        break;
    case 2:
    case 10:
        BattleMenu_SetHelpTextRequest(s, 0, s->t[a - 10].v);
        break;
    case 5:
        BattleMenu_SetHelpTextRequest(s, 1, 0xb883);
        break;
    case 6:
        Text_SetPrimaryArgument(gBattleMenuRetainedChoiceState);
        BattleMenu_SetHelpTextRequest(s, 1, 0xb88d);
        break;
    }
}
