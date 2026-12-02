#include "types.h"

extern char gBattleVisualIndicatorNodeResourceName2[];
extern char gBattleVisualIndicatorNodeResourceName3[];
extern char gBattleVisualIndicatorNodeResourceName4[];
extern char gBattleVisualIndicatorNodeResourceName7[];
extern char gBattleVisualNumericDamageNodeResourceName[];
extern char gBattleVisualNumericEntryResourceName[];
extern char gBattleVisualNumericNodeResourceName[];
extern char gBattleVisualPositionedEntryResourceName[];

const char *gBattleVisualIndicatorResourceNames[8] = {
    gBattleVisualNumericNodeResourceName,
    gBattleVisualNumericDamageNodeResourceName,
    gBattleVisualIndicatorNodeResourceName2,
    gBattleVisualIndicatorNodeResourceName3,
    gBattleVisualIndicatorNodeResourceName4,
    gBattleVisualNumericEntryResourceName,
    gBattleVisualPositionedEntryResourceName,
    gBattleVisualIndicatorNodeResourceName7,
};
