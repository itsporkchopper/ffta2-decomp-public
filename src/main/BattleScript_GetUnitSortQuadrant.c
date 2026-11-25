#include "types.h"
extern s16 gBattleScriptSortCenterY;
extern s16 gBattleScriptSortCenterX;
s32 BattleScript_GetUnitSortQuadrant(s16 *projectedPosition)
{
    s32 dy = projectedPosition[1] - gBattleScriptSortCenterY;
    s32 dx = projectedPosition[0] - gBattleScriptSortCenterX;
    if (dy <= 0) {
        if (dx > 0) {
            return 1;
        }
        return 0;
    }
    if (dx > 0) {
        return 2;
    }
    return 3;
}
