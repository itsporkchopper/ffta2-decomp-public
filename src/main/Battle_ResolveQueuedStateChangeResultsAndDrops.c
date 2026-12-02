#include "battle_context.h"
#include "unit.h"
#include "battle_action.h"

typedef struct StateChangeRecordView {
    struct StateChangeRecordView *next;
    u8 pad4[0xc];
    s32 unit;
    u16 stateChangeKind;
    u16 sameUnitSelfEffectRequested : 1;
    u16 b1 : 1;
    u16 fromSelfAbilityEffect : 1;
    u16 dropQueryOverrideRequested : 1;
} StateChangeRecordView;

typedef struct ItemNotificationView {
    u8 pad0[0x10];
    u16 itemId;
    u8 pad12[10];
    u8 notificationKind;
} ItemNotificationView;

typedef struct StateChangeWorkContextView {
    u8 pad0[0xc];
    StateChangeRecordView *stateChangeRecordHead;
    void *queuedSelfEffects;
} StateChangeWorkContextView;

extern BattleActionResult *Battle_AppendActionResultNode(BattleActionList *);
extern StateChangeRecordView *List_Remove(StateChangeRecordView *, StateChangeRecordView *);
extern void *List_Append(void *, void *);
extern s32 Unit_TestFlagSafe(s32, s32);
extern BattleUnitResult *Battle_AppendUnitResultNode(BattleActionResult *, s32, s32);
extern void Unit_SetFlag(s32, s32, s32);
extern u32 Unit_GetProperty(s32, s32);
extern u16 BattleCalc_CallFunction(void *, s32, s32, void *, s32);
extern void Inventory_AdjustQuantity(u32, s32);
extern void *Mem_AllocHeap5Tail(u32);
extern void MI_CpuFill8(void *, u32, u32);
extern u8 gBattleQueuedStateChangeDropQueryArgumentFormatStorage[];

static inline BOOL chk400(BattleUnitResult *unitResultNode) { return (Unit_GetProperty(unitResultNode->unit, 8) & 0x400) != 0; }
static inline BOOL chk1(BattleUnitResult *unitResultNode) { return (Unit_GetProperty(unitResultNode->unit, 8) & UNIT_FLAG_ENEMY_SIDE) != 0; }

#pragma opt_lifetimes off
#pragma opt_common_subs off
void Battle_ResolveQueuedStateChangeResultsAndDrops(BattleContext *battleContext, BattleActionList *resultListOwner, StateChangeWorkContextView *resultWorkContext)
{
    u8 *calculationContextBase;
    StateChangeRecordView *n;
    StateChangeRecordView *m;
    BattleUnitResult *unitResultNode;
    BattleActionResult *actionResultNode;
    if (resultWorkContext->stateChangeRecordHead == 0) return;
    actionResultNode = Battle_AppendActionResultNode(resultListOwner);
    actionResultNode->actionPresentationMode = 2;
    n = resultWorkContext->stateChangeRecordHead;
    goto c1;
b1:
    if (n->stateChangeKind == 2) {
        m = resultWorkContext->stateChangeRecordHead;
        goto c2;
    b2:
        if (m != n && n->unit == m->unit) m->stateChangeKind = 3;
        m = m->next;
    c2:
        if (m != 0) goto b2;
    }
    n = n->next;
c1:
    if (n != 0) goto b1;
    n = resultWorkContext->stateChangeRecordHead;
    goto c3;
b3:
    m = n->next;
    resultWorkContext->stateChangeRecordHead = List_Remove(resultWorkContext->stateChangeRecordHead, n);
    if (n->stateChangeKind == 3) goto next;
    if (n->stateChangeKind == 0 && Unit_TestFlagSafe(n->unit, 1) == 0) goto next;
    unitResultNode = Battle_AppendUnitResultNode(actionResultNode, 0, 0);
    unitResultNode->unit = n->unit;
    unitResultNode->stateAnimationId = (u8)(n->stateChangeKind | ((n->sameUnitSelfEffectRequested || n->fromSelfAbilityEffect) ? 0x80 : 0));
    unitResultNode->dropItemId = 0;
    if (n->sameUnitSelfEffectRequested) {
        unitResultNode->sameUnitSelfEffectRequested = 1;
        Unit_SetFlag(unitResultNode->unit, 5, 0);
        resultWorkContext->queuedSelfEffects = List_Append(resultWorkContext->queuedSelfEffects, n);
        goto next;
    }
    if ((unitResultNode->stateAnimationId & 0x7f) == 0 && !chk400(unitResultNode) && chk1(unitResultNode) && !n->fromSelfAbilityEffect) goto work;
    if (!n->dropQueryOverrideRequested) goto next;
work:
    unitResultNode->dropItemId = BattleCalc_CallFunction(calculationContextBase + 0xc400, 4, 0x4007, gBattleQueuedStateChangeDropQueryArgumentFormatStorage, unitResultNode->unit);
    if (unitResultNode->dropItemId != 0) {
        Inventory_AdjustQuantity(unitResultNode->dropItemId, 1);
        n = Mem_AllocHeap5Tail(0x20);
        MI_CpuFill8(n, 0, 0x20);
        ((ItemNotificationView *)n)->itemId = unitResultNode->dropItemId;
        ((ItemNotificationView *)n)->notificationKind = 0;
        resultListOwner->notifications = List_Append(resultListOwner->notifications, n);
    }
next:
    n = m;
c3:
    calculationContextBase = &battleContext->spriteResourceCache.unk_0000[0x6c];
    if (n != 0) goto b3;
}
