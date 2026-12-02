#include "battle_action.h"
#include "battle_arrow_curve.h"

typedef struct { u8 pad[0xc]; BattleActionResult *actionContext; u8 pad2[0x18]; u32 stateFlags; } UnitArrowVisualStateAccess;
typedef struct { u8 pad[8]; UnitArrowVisualStateAccess *visualState; void (*yield)(s32); } UnitArrowCurveTaskAccess;

extern BattleUnitResult *Battle_GetPrimaryActionUnitList(BattleActionResult *actionResultNode);
extern void Battle_ClearArrowCardInstances(void);
extern void Curve_EvaluatePointF32(BattleArrowCurvePoint *out, BattleArrowCurvePoint *controlPoints, s32 pointCount, float parameter);
extern void Battle_DecayArrowCardsRepeated(u32 n);
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern s32 BattleVisual_PresentUnitActionStep(UnitArrowVisualStateAccess *visualState, u32 unitSlotIndex, u32 nextUnitSlot, u32 startIndex);

void BattleVisual_RunUnitArrowCurveTask(UnitArrowCurveTaskAccess *task) {
    UnitArrowVisualStateAccess *visualState = task->visualState;
    BattleUnitResult *unitLink;
    u16 rotation;
    s32 curveX, curveY, curveZ;
    float t;
    u32 unitSlotIndex, z;
    struct {
        BattleArrowCurvePoint sample;
        BattleArrowCurve curve;
    } curveWorkspace;

    unitLink = Battle_GetPrimaryActionUnitList(visualState->actionContext);
    BattleVisual_BuildArrowCurveBetweenUnits(visualState->actionContext->actingUnit, unitLink->unit, &curveWorkspace.curve, 0);
    Battle_ClearArrowCardInstances();
    rotation = 0;
    t = 0;
    goto cond;
body:
    {
        Curve_EvaluatePointF32(&curveWorkspace.sample, curveWorkspace.curve.points, curveWorkspace.curve.pointCount, t);
        curveX = 100.0f * curveWorkspace.sample.x;
        curveY = 100.0f * curveWorkspace.sample.y;
        curveZ = 100.0f * curveWorkspace.sample.z;
        Battle_AppendProjectedArrowCard((s16)curveX, (s16)curveY, (s16)curveZ, 0x1f, rotation, 0);
        task->yield(1);
        rotation = rotation - 0xfff;
        Battle_DecayArrowCardsRepeated(7);
        t = t + curveWorkspace.curve.parameterStep;
    }
cond:
    if (t < curveWorkspace.curve.parameterLimit) goto body;
    unitSlotIndex = Unit_GetProperty(unitLink->unit, 2) & 0xff;
    BattleVisual_PresentUnitActionStep(visualState, unitSlotIndex, 0, 0);
    Battle_ClearArrowCardInstances();
    visualState->stateFlags &= ~4;
}
