#include "types.h"
typedef struct { u8 pad[0x20]; u32 f20; } R;
extern u32 *Battle_GetCurrentAiActionList(u32 a);
extern R *Battle_FindAiAbilityUnitRecordInList(u32 *l, s32 a, s32 b);
extern s32 Battle_SelectAiAbilityTargetPosition(u32 self, s32 a, s32 b, s32 c, s32 d, u8 *e, u8 *f, u8 *g, u8 *h);
s32 Battle_SelectAiAbilityTargetPositionAndMarkFailure(u32 self, s32 a, s32 b, s32 c, s32 d, u8 *e, u8 *f, u8 *g, u8 *h)
{
    s32 n = Battle_SelectAiAbilityTargetPosition(self, a, b, c, d, e, f, g, h);
    R *r;
    if (n <= 0) {
        r = Battle_FindAiAbilityUnitRecordInList(Battle_GetCurrentAiActionList(self), a, b);
        if (r != 0) r->f20 |= 0x40;
    }
    return n;
}
