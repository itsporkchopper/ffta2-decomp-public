#include "types.h"

typedef struct { float x, y, z; } V3;
typedef struct { u8 pad[0xc]; u8 *actionContext; u8 pad2[0x18]; u32 f28; } UnitArrowVisualStateAccess;
typedef struct { u8 pad[8]; UnitArrowVisualStateAccess *visualState; void (*yield)(s32); } UnitArrowCurveTaskAccess;
typedef struct { u8 pad[0x10]; u32 unit; } ArrowTargetLinkAccess;
typedef struct { u8 pad[0x38]; u32 unit; } ActionReferenceUnitAccess;
typedef struct { u8 pad[0x60]; float lim; float step; u32 a2; } ArrowCurveParametersAccess;
typedef struct { u8 pad[0xc]; ActionReferenceUnitAccess *actionContext; } UnitArrowContextAccess;

extern ArrowTargetLinkAccess *Battle_GetPrimaryActionUnitList(void *a);
extern void BattleVisual_BuildArrowCurveBetweenUnits(u32 a, u32 b, void *c, u32 d);
extern void Battle_ClearArrowCardInstances(void);
extern V3 Curve_EvaluatePointF32(void *buf, u32 a, float t);
extern void Battle_AppendProjectedArrowCard(s32 a, s32 b, s32 c, u32 d, u32 e, u32 f);
extern void Battle_DecayArrowCardsRepeated(u32 a);
extern u32 Unit_GetProperty(u32 a, u32 b);
extern s32 BattleVisual_PresentUnitActionStep(UnitArrowVisualStateAccess *p, u32 id, u32 b, u32 c);

void BattleVisual_RunUnitArrowCurveTask(UnitArrowCurveTaskAccess *task) {
    UnitArrowVisualStateAccess *visualState = task->visualState;
    ArrowTargetLinkAccess *unitLink;
    u16 cnt;
    s32 curveX, curveY, curveZ;
    float t;
    u32 id, z;
    struct { V3 v; u32 gap; ArrowCurveParametersAccess buf; } curveWorkspace;

    unitLink = Battle_GetPrimaryActionUnitList(((UnitArrowContextAccess *)visualState)->actionContext);
    BattleVisual_BuildArrowCurveBetweenUnits(((UnitArrowContextAccess *)visualState)->actionContext->unit, unitLink->unit, &curveWorkspace.buf, 0);
    Battle_ClearArrowCardInstances();
    cnt = 0;
    t = 0;
    goto cond;
body:
    {
        curveWorkspace.v = Curve_EvaluatePointF32(&curveWorkspace.buf, curveWorkspace.buf.a2, t);
        curveX = 100.0f * curveWorkspace.v.x;
        curveY = 100.0f * curveWorkspace.v.y;
        curveZ = 100.0f * curveWorkspace.v.z;
        Battle_AppendProjectedArrowCard((s16)curveX, (s16)curveY, (s16)curveZ, 0x1f, cnt, 0);
        task->yield(1);
        cnt = cnt - 0xfff;
        Battle_DecayArrowCardsRepeated(7);
        t = t + curveWorkspace.buf.step;
    }
cond:
    if (t < curveWorkspace.buf.lim) goto body;
    id = Unit_GetProperty(unitLink->unit, 2) & 0xff;
    BattleVisual_PresentUnitActionStep(visualState, id, 0, 0);
    Battle_ClearArrowCardInstances();
    visualState->f28 &= ~4;
}
