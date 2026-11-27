#include "types.h"

extern u8 *AbilityData_GetRecord(u32 a);
extern u32 Battle_RunAbilityChoiceTargetSelection(u32 a, u32 b, u32 c, u32 d, u32 *e, u32 s, u8 f, u8 g, u32 h);
extern u32 Battle_RunTargetUnitAbilitySelection(u32 a, u32 b, u32 c, u32 d, u32 *e, u32 s, u8 f, u8 g, u32 h);
extern u32 Battle_ConfirmAbilityTargetWithCamera(u32 a, u32 b, u32 c, u32 d, u32 *e, u8 f, u8 g, u32 h, u32 i, u16 j, u32 k);

u32 Battle_RunAbilityTargetSelectionByType(u32 a, u32 b, u32 c, u32 d, u32 *e, u32 s, u8 f, u8 g, u32 h, u32 i, u32 j, u16 l, u32 k)
{
    if (i == 0) {
        switch (AbilityData_GetRecord((u16)*e)[0xf]) {
        case 1:
            if (j != 0) return Battle_RunAbilityChoiceTargetSelection(a, b, c, d, e, s, f, g, h);
            break;
        case 10:
            return Battle_RunTargetUnitAbilitySelection(a, b, c, d, e, s, f, g, h);
        }
    }
    return Battle_ConfirmAbilityTargetWithCamera(a, b, c, d, e, f, g, h, i, l, k);
}
