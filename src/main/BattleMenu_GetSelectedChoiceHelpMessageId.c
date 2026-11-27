#include "types.h"

typedef struct {
    u8 pad0[0x7c];
    u32 f7c;
    u32 pad80;
    u32 f84;
    u8 pad1[0x5c4 - 0x88];
    struct { u16 v; u16 pad; u32 pad2; } t[8];
    u8 pad2[0x7e0 - 0x5c4 - 64];
    u32 b0 : 8;
    u32 state : 7;
    u32 b15 : 1;
    u32 sub : 4;
    u32 b20 : 9;
    u32 f29 : 1;
    u32 b30 : 2;
} S;

extern u16 gBattleMenuRetainedChoiceState;
extern s32 Obj_GetSelectedItemById(u32 h);
extern u32 Unit_GetProperty(u32 a, u32 b);

u16 BattleMenu_GetSelectedChoiceHelpMessageId(S *s)
{
    s32 a = Obj_GetSelectedItemById(s->f84);
    switch (s->state) {
    case 0:
        switch (a) {
        case 4: return 0x908b;
        case 3: return 0x908a;
        case 2: return 0x9089;
        case 1: {
            u32 d;
            if (s->f29 != 0 || (d = s->sub) == 12 || d == 15) {
                return 0x90e0;
            }
            if (d == 14) return 0x90de;
            if (d == 13) return 0x90df;
            return d + 0x90d3;
        }
        }
        break;
    case 1:
        switch (a) {
        case 5: return 0x7c37;
        case 6: return Unit_GetProperty(s->f7c, 10) + 0x7530;
        case 7: return Unit_GetProperty(s->f7c, 11) + 0x7530;
        case 8: return 0x7586;
        case 9: return 0x908c;
        }
        break;
    case 2:
    case 5:
    case 6:
    case 7:
    case 10:
    case 12:
        return s->t[a - 10].v + 0x7918;
    case 3:
    case 4:
    case 8:
    case 9:
    case 11:
        return gBattleMenuRetainedChoiceState + 0x7918;
    }
    return 0xffff;
}
