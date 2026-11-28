#include "types.h"
extern u32 *Battle_GetUnitTable(void);
extern s32 Unit_PassesObserverHiddenStateFilter(u32 observerUnit, u32 candidateUnit);
extern s32 Unit_GetProperty(u32 unit, s32 propertyId);
extern s32 Unit_TestStateFlagOne(u32 unit);
extern void Battle_AccumulateUnitInfluenceOnAiGrid(u32 *aiContext, u32 influencingUnit);
static inline BOOL chk(u32 unit) { return (Unit_GetProperty(unit, 8) & 0x20) != 0; }
typedef struct { u8 p[0xc]; void (*yieldCallback)(s32); } AiInfluenceYieldContextView;
void Battle_AccumulateAiUnitInfluenceGrid(u32 *aiContext, AiInfluenceYieldContextView *yieldContext)
{
    u32 candidateUnit;
    s32 unitTableIndex;
    s32 processedUnitsSinceYield;
    unitTableIndex = processedUnitsSinceYield = 0;
    goto cond;
body:
    {
        candidateUnit = Battle_GetUnitTable()[unitTableIndex];
        if (candidateUnit == 0) goto next;
        if (Unit_PassesObserverHiddenStateFilter(*aiContext, candidateUnit) == 0) goto next;
        if (chk(candidateUnit)) goto next;
        if (Unit_TestStateFlagOne(candidateUnit) != 0) goto next;
        if (candidateUnit == *aiContext) goto next;
        Battle_AccumulateUnitInfluenceOnAiGrid(aiContext, candidateUnit);
        processedUnitsSinceYield++;
        if (yieldContext != 0 && processedUnitsSinceYield >= 3) {
            processedUnitsSinceYield = 0;
            yieldContext->yieldCallback(1);
        }
    }
next:
    unitTableIndex++;
cond:
    if (unitTableIndex < 0x12) goto body;
}
