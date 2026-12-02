#include "types.h"
typedef struct UnitResultNodeView UnitResultNodeView;
extern UnitResultNodeView *Battle_GetPrimaryActionUnitList(u32 actionResultNode);
extern UnitResultNodeView *Battle_GetNextActionUnitEntry(u32 actionResultNode, UnitResultNodeView *unitResultNode);
extern void Battle_MoveUnitDisplacementMarkToFinalStep(UnitResultNodeView *unitResultNode);
void Battle_MoveDisplacementMarksToFinalUnitResults(u32 actionResultNode)
{
    UnitResultNodeView *unitResultNode = Battle_GetPrimaryActionUnitList(actionResultNode);
    goto cond;
body:
    Battle_MoveUnitDisplacementMarkToFinalStep(unitResultNode);
    unitResultNode = Battle_GetNextActionUnitEntry(actionResultNode, unitResultNode);
cond:
    if (unitResultNode != 0) goto body;
}
