#include "types.h"
extern BOOL BattleVisual_IsNumericDisplayNode(void *);
BOOL BattleVisual_IsNegativeKindDisplayNode(u8 *p)
{
    s32 v;
    if (BattleVisual_IsNumericDisplayNode(p) != 0) return 0;
    v = *(s32 *)(p + 0xc);
    if (v == 3) return 0;
    if (v == 6) return 0;
    if (v >= 2) {
        if (p) return 0;
        else return 0;
    }
    return 1;
}
