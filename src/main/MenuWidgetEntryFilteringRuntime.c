#include "entry_data.h"
#include "entry_state.h"
#include "menu_widget_kinds.h"

typedef struct {
    u32 mask;
    u32 followingRecordWord;
} MenuWidgetFilterMaskView;

typedef struct {
    u8 type;
    u8 ignoresSaveFlag;
    u8 elapsedDaysLimit;
} MenuWidgetListingPriorityRule;

typedef struct {
    u8 state;
    u8 followingRecordBytes[7];
} MenuWidgetFilterMappingView;

u8 gMenuWidgetEntryOrderCompactionPending[4];

extern const u8 gMenuWidgetSavedByteChoiceCodesStorage[];
extern const u32 gMenuWidgetEntryStateOrderFilterMasks[];
extern const MenuWidgetListingPriorityRule gMenuWidgetEntryListingPriorityRuleStorage[];
extern const MenuWidgetFilterMaskView gMenuWidgetFirstEntryStateFilterMask[5];
extern const MenuWidgetFilterMappingView gMenuWidgetEntryStateFilterRecordTailStorage[];
extern s16 gMenuWidgetEntryStateOrderCache[];

extern u32 SaveData_GetByteVariable(u32 variableId);
extern s32 SaveData_GetFlag(u16 flagId);
extern void MenuWidget_GetEntryResultValues(u32 entryId, void *valuesOut, u32 mode);
extern void MI_CpuFill8(void *destination, u32 fillByte, u32 byteCount);
extern u8 *SaveData_GetMainBlock(void);
extern u32 SaveData_GetCalendarMonth(u8 v);
extern u32 SaveData_GetCalendarDayOfMonth(u8 v);
extern u32 EventScript_GetSavedEventState(u16 v);
extern u32 UnitRoster_HasLearnedAbility(u16 v, u32 f);
extern s32 MenuWidget_IsEntryFlagSet(u32 entryId);
extern void MenuWidget_RecountTypeOneAndTwoStateFilteredEntries(void);

extern MenuWidgetSavedEntryRecord *MenuWidget_GetSavedEntryRecord(u32 i);
extern s32 MenuWidget_IsEntryRecordInStatesThreeToEightOrTenToTwelve(MenuWidgetSavedEntryRecord *savedEntryRecord);
extern s32 MenuWidget_IsEntryStateFour(MenuWidgetSavedEntryRecord *savedEntryRecord);
extern s32 MenuWidget_IsEntryRecordInStatesFiveSixEightTenToTwelveOrFourteen(MenuWidgetSavedEntryRecord *savedEntryRecord);
extern s32 MenuWidget_IsEntryRecordInStatesSevenEightOrTwelve(MenuWidgetSavedEntryRecord *savedEntryRecord);
extern s32 MenuWidget_HasEntryResultCodeTwoOrThree(MenuWidgetSavedEntryRecord *savedEntryRecord);
extern s32 MenuWidget_HasNonzeroEntryRecordResultCode(MenuWidgetSavedEntryRecord *savedEntryRecord);
extern s32 MenuWidget_EvaluateSavedByteChoices(u32 *tab, s32 cnt);
extern s32 MenuWidget_BuildEntryGroupSummaryFromRecords(u32 entryId, MenuWidgetEntryGroupSummary *summaryOut);
extern s32 MenuWidget_BuildEntryGroupSummaryFromSceneParameters(u32 entryId, MenuWidgetEntryGroupSummary *summaryOut, u16 *sceneParameters);

typedef struct { u32 firstValue : 10; u32 firstCode : 6; u32 secondValue : 10; u32 secondCode : 6; } MenuWidgetResultValueCodePairs;
typedef struct {
    u8 pad[0x4c];
    u16 h4c;
    u8 b4e;
    u8 b4f;
    MenuWidgetResultValueCodePairs p50;
    MenuWidgetResultValueCodePairs p54;
    u8 pad2[2];
    s8 s5a, s5b, s5c, s5d;
} MenuWidgetEntryResultSourceView;
void MenuWidget_DecodeEntryResultValues(MenuWidgetEntryResultSourceView *source, MenuWidgetEntryResultValues *resultOut, s32 includeFourthEntry)
{
    if (source == 0 || resultOut == 0) return;
    MI_CpuFill8(resultOut, 0, 0x1e);
    resultOut->unk_00 = source->h4c;
    resultOut->unk_02 = source->b4e;
    resultOut->unk_04 = source->b4f;
    resultOut->entryCount = 0;
    if (source->p50.firstCode != 0) {
        resultOut->entries[resultOut->entryCount].value = source->p50.firstValue;
        resultOut->entries[resultOut->entryCount].code = source->p50.firstCode;
        resultOut->entryCount++;
    }
    if (source->p50.secondCode != 0) {
        resultOut->entries[resultOut->entryCount].value = source->p50.secondValue;
        resultOut->entries[resultOut->entryCount].code = source->p50.secondCode;
        resultOut->entryCount++;
    }
    if (source->p54.firstCode != 0) {
        resultOut->entries[resultOut->entryCount].value = source->p54.firstValue;
        resultOut->entries[resultOut->entryCount].code = source->p54.firstCode;
        resultOut->entryCount++;
    }
    if (includeFourthEntry != 0 && source->p54.secondCode != 0) {
        resultOut->entries[resultOut->entryCount].value = source->p54.secondValue;
        resultOut->entries[resultOut->entryCount].code = source->p54.secondCode;
        resultOut->entryCount++;
    }
    resultOut->values[0] = source->s5a;
    resultOut->values[1] = source->s5b;
    resultOut->values[2] = source->s5c;
    resultOut->values[3] = source->s5d;
}

s32 MenuWidget_HasEntryResultValues(MenuWidgetEntryResultValues *result)
{
    s32 valueIndex;
    if (result == 0) return 0;
    if (result->unk_00 != 0) return 1;
    if (result->unk_02 != 0) return 1;
    if (result->unk_04 != 0) return 1;
    if (result->entryCount != 0) return 1;
    valueIndex = 0;
    goto cond;
body:
    if (result->values[valueIndex] != 0) return 1;
    valueIndex++;
cond:
    if (valueIndex < 4) goto body;
    return 0;
}

#pragma opt_common_subs off
#pragma opt_loop_invariants off
#define COUNT() (src != 0 ? MenuWidget_BuildEntryGroupSummaryFromSceneParameters(id, &buf, src) : MenuWidget_BuildEntryGroupSummaryFromRecords(id, &buf))

s32 MenuWidget_MatchesEntryFilter(u32 filterMask, s32 id, s32 flag, u16 *src)
{
    MenuWidgetEntryGroupSummary buf;
    s32 i;
    MenuWidgetSavedEntryRecord *savedEntryRecord;
    MenuEntryDefinition *entryDefinition;
    s32 memberCount;
    s32 k;
    u16 *memberEntryIds;
    MenuWidgetSavedEntryRecord *memberRecord;
    entryDefinition = 0;
    savedEntryRecord = MenuWidget_GetSavedEntryRecord(id);
    if (src == 0) entryDefinition = SystemData_GetMenuEntryDefinition(id);
    if (flag == 0) {
        if (src != 0) {
            if (src[0] != 0 && id != src[0]) return 0;
        } else {
            if (entryDefinition->entryKind == 5) return 0;
        }
    }
    if (filterMask & 0x400) {
        if (savedEntryRecord->state == 5) return 1;
        memberCount = COUNT();
        k = 0;
        memberEntryIds = buf.entryIds;
        goto c1;
    b1:
        if (MenuWidget_GetSavedEntryRecord(memberEntryIds[k])->state == 0xa) return 1;
        k++;
    c1:
        if (k < memberCount) goto b1;
    }
    if (filterMask & 0x4000) {
        if (savedEntryRecord->state == 8) return 1;
        memberCount = COUNT();
        if (buf.flags.containsIneligibleEntry == 0) {
            i = 0;
            memberEntryIds = buf.entryIds;
            goto c2;
        b2:
            if (MenuWidget_GetSavedEntryRecord(memberEntryIds[i])->state == 8) return 1;
            i++;
        c2:
            if (i < memberCount) goto b2;
        }
    }
    if (savedEntryRecord->state == 6) {
        if (filterMask & 0x800) {
            if (MenuWidget_HasEntryResultCodeTwoOrThree(savedEntryRecord) != 0) return 1;
        }
        if (filterMask & 0x1000) {
            if (MenuWidget_HasEntryResultCodeTwoOrThree(savedEntryRecord) == 0) return 1;
        }
    }
    if (savedEntryRecord->state == 8) {
        if (filterMask & 0x8000) {
            if (MenuWidget_HasEntryResultCodeTwoOrThree(savedEntryRecord) != 0) return 1;
        }
        if (filterMask & 0x10000) {
            if (MenuWidget_HasEntryResultCodeTwoOrThree(savedEntryRecord) == 0) return 1;
        }
    }
    if (src != 0) {
        if (((u8 *)src)[0x21] & 2) return 0;
    } else {
        if (entryDefinition->entryKind == 3) {
            if (filterMask & 0x40000000) {
                if (entryDefinition->gridFlags.shownOnGrid != 0) {
                    if (MenuWidget_IsEntryFlagSet(id) != 0) return 1;
                }
            }
            return 0;
        }
    }
    if (filterMask & 0x40000000) {
        if (MenuWidget_HasNonzeroEntryRecordResultCode(savedEntryRecord) != 0) return 1;
    }
    if (filterMask & 0x10000000) {
        if (MenuWidget_HasNonzeroEntryRecordResultCode(savedEntryRecord) != 0) return 1;
    }
    if (filterMask & 0x20000000) {
        if (MenuWidget_IsEntryFlagSet(id) != 0) return 1;
    }
    if (filterMask & 0x2100) {
        memberCount = COUNT();
        k = i = 0;
        flag = (s32)buf.entryIds; /* flag is dead here: it holds the ids base */
        goto c3;
    b3:
        if (MenuWidget_IsEntryRecordInStatesSevenEightOrTwelve(MenuWidget_GetSavedEntryRecord(((u16 *)flag)[k])) != 0) {
            i = 1;
            goto e3;
        }
        k++;
    c3:
        if (k < memberCount) goto b3;
    e3:
        memberEntryIds = buf.entryIds;
        k = 0;
        goto c4;
    b4:
        {
            memberRecord = MenuWidget_GetSavedEntryRecord(memberEntryIds[k]);
            if (i == 0 && (filterMask & 0x100) != 0) {
                if (memberRecord->state == 3) return 1;
            }
            if ((filterMask & 0x2000) != 0 && i != 0) return 1;
        }
        k++;
    c4:
        if (k < memberCount) goto b4;
    }
    id = 0;
    goto c5;
b5:
    if (filterMask & gMenuWidgetFirstEntryStateFilterMask[id].mask) {
        if (gMenuWidgetEntryStateFilterRecordTailStorage[id].state == savedEntryRecord->state) return 1;
    }
    id++;
c5:
    if (id < sizeof(gMenuWidgetFirstEntryStateFilterMask) / sizeof(gMenuWidgetFirstEntryStateFilterMask[0])) goto b5;
    if (filterMask & 0x40) {
        if (savedEntryRecord->state == 1 || savedEntryRecord->state == 2) {
            if (src != 0) {
                if (((u8 *)src)[0x21] & 4) return 1;
            } else {
                if (entryDefinition->entryKind == 4) return 1;
            }
        }
    }
    return 0;
}
#pragma opt_common_subs reset
#pragma opt_loop_invariants reset
#undef COUNT

void MenuWidget_CompactSavedEntryStateOrders(u32 filterIndex)
{
    MenuWidgetSavedEntryRecord *savedEntryRecord;
    unsigned long filterMask = gMenuWidgetEntryStateOrderFilterMasks[filterIndex];
    s32 z;
    s32 lowestOrder;
    s32 entryId;
    u8 entryStateOrder;
    u8 targetOrder = 1;
    u8 orderToMove;
    goto cond;
body:
        entryId = 0; z = entryId;
        lowestOrder = 0x100;
        goto c1;
    b1:
        if (MenuWidget_MatchesEntryFilter(filterMask, (u16)entryId, z, (void *)z) != 0) {
            entryStateOrder = MenuWidget_GetSavedEntryRecord((u16)entryId)->stateOrder & 0xff;
            if (entryStateOrder >= targetOrder) { if (entryStateOrder < lowestOrder) lowestOrder = entryStateOrder; }
        }
        entryId++;
    c1:
        if (entryId < 0x200) goto b1;
        if (lowestOrder == 0x100) goto done;
        orderToMove = lowestOrder;
        if (orderToMove > targetOrder) {
            entryId = 0; z = entryId;
            goto c2;
        b2:
            if (MenuWidget_MatchesEntryFilter(filterMask, (u16)entryId, z, (void *)z) != 0) {
                savedEntryRecord = MenuWidget_GetSavedEntryRecord((u16)entryId);
                if (savedEntryRecord->stateOrder == orderToMove) savedEntryRecord->stateOrder = targetOrder;
            }
            entryId++;
        c2:
            if (entryId < 0x200) goto b2;
            gMenuWidgetEntryStateOrderCache[filterIndex] = targetOrder;
        }
    targetOrder++;
cond:
    if (targetOrder < 0xff) goto body;
done:
    if (gMenuWidgetEntryStateOrderCache[filterIndex] == -1) gMenuWidgetEntryStateOrderCache[filterIndex] = targetOrder - 1;
}

#pragma opt_propagation off
#pragma opt_lifetimes off
void MenuWidget_DecrementSavedEntryStateOrders(u32 filterIndex)
{
    u32 filterMask; s32 entryId, z;
    entryId = 0; z = entryId; filterMask = gMenuWidgetEntryStateOrderFilterMasks[filterIndex];
    goto cond;
body:
    if (MenuWidget_MatchesEntryFilter(filterMask, (u16)entryId, z, (u16 *)z) != 0) {
        MenuWidgetSavedEntryRecord *savedEntryRecord = MenuWidget_GetSavedEntryRecord((u16)entryId);
        if (savedEntryRecord->stateOrder > 1) savedEntryRecord->stateOrder--;
    }
    entryId++;
cond:
    if (entryId < 0x200) goto body;
}
#pragma opt_propagation reset
#pragma opt_lifetimes reset

typedef struct { u8 p[0x21]; u8 b21; } MenuWidgetSceneEntryFilterView;
void MenuWidget_TransitionEntryState(u32 entryId, u32 newState, MenuWidgetSceneEntryFilterView *sceneEntryParameters)
{
    MenuWidgetEntryGroupSummary groupSummary;
    MenuWidgetSavedEntryRecord *savedEntryRecord;
    s32 stateOrder, a, n;
    u8 resultBuffer[0x20];
    u32 filterIndex, previousState;
    savedEntryRecord = MenuWidget_GetSavedEntryRecord(entryId);
    stateOrder = -1;
    filterIndex = 5;
    if (newState >= 0xf) return;
    previousState = savedEntryRecord->state;
    if (previousState == newState) return;
    switch (newState) {
    case 2:
        filterIndex = 0;
        break;
    case 3:
        if (previousState != 7) filterIndex = 1;
        break;
    case 7:
        if (previousState != 3) filterIndex = 1;
        break;
    case 8:
        filterIndex = 2;
        break;
    case 9:
        filterIndex = 3;
        break;
    }
    if (filterIndex != 5) {
        if (gMenuWidgetEntryStateOrderCache[filterIndex] == -1) MenuWidget_CompactSavedEntryStateOrders(filterIndex);
        stateOrder = gMenuWidgetEntryStateOrderCache[filterIndex];
    }
    if (stateOrder != -1) {
        stateOrder = stateOrder + 1;
        if (stateOrder > 0xff) {
            MenuWidget_DecrementSavedEntryStateOrders(filterIndex);
            stateOrder = 0xff;
        }
        savedEntryRecord->stateOrder = stateOrder;
        gMenuWidgetEntryStateOrderCache[filterIndex] = stateOrder;
        gMenuWidgetEntryOrderCompactionPending[filterIndex] = 1;
    }
    a = MenuWidget_IsEntryRecordInStatesThreeToEightOrTenToTwelve(savedEntryRecord);
    *(u8 *)savedEntryRecord = (*(u8 *)savedEntryRecord & ~0xf) | (newState & 0xf);
    if (MenuWidget_IsEntryRecordInStatesThreeToEightOrTenToTwelve(savedEntryRecord) != 0 || a != 0) MenuWidget_RecountTypeOneAndTwoStateFilteredEntries();
    if (MenuWidget_IsEntryStateFour(savedEntryRecord) != 0) {
        if ((a = MenuWidget_MatchesEntryFilter(0x200, entryId, 0, (u16 *)sceneEntryParameters)) == 0) return;
        { u8 *mainBlock = SaveData_GetMainBlock(); *(u16 *)(mainBlock + 0x3390) |= 0x2000; return; }
    }
    if ((a = MenuWidget_IsEntryRecordInStatesFiveSixEightTenToTwelveOrFourteen(savedEntryRecord)) == 0) return;
    if ((a = MenuWidget_MatchesEntryFilter(0x19c00, entryId, 1, (u16 *)sceneEntryParameters)) == 0) return;
    n = 0;
    if (sceneEntryParameters != 0) {
        if (sceneEntryParameters->b21 & 1) n = 1;
    } else {
        MenuWidget_BuildEntryGroupSummaryFromRecords(entryId, &groupSummary);
        MenuWidget_GetEntryResultValues(groupSummary.representativeEntryId, resultBuffer, 1);
        if (MenuWidget_HasEntryResultValues((MenuWidgetEntryResultValues *)resultBuffer) == 0) n = 1;
    }
    if (n != 0) {
        u8 *mainBlock = SaveData_GetMainBlock(); *(u16 *)(mainBlock + 0x3390) |= 0x4000; return;
    } else {
        u8 *mainBlock = SaveData_GetMainBlock(); *(u16 *)(mainBlock + 0x3390) |= 0x8000; return;
    }
}

u32 MenuWidget_ClassifyEntryPrerequisites(u32 entryId)
{
    MenuEntryDefinition *entryDefinition;
    u32 hasPrerequisite;
    hasPrerequisite = 0;
    if (entryId >= 0x200) return 0;
    entryDefinition = SystemData_GetMenuEntryDefinition(entryId);
    if (entryDefinition->entryKind == 5) return 0;
    if (entryDefinition->requiredEventState != 0) {
        if (EventScript_GetSavedEventState(entryDefinition->requiredEventState) < entryDefinition->requiredEventState) return 0;
        hasPrerequisite = 1;
    }
    if (entryDefinition->requiredSaveFlagId != 0) {
        if (SaveData_GetFlag(entryDefinition->requiredSaveFlagId) == 0) return 0;
        hasPrerequisite = 1;
    }
    if (entryDefinition->requiredByteVariableId != 0) {
        if (SaveData_GetByteVariable(entryDefinition->requiredByteVariableId) < entryDefinition->requiredByteVariableMin) return 0;
        hasPrerequisite = 1;
    }
    if (entryDefinition->month != 0) {
        if (entryDefinition->month != SaveData_GetCalendarMonth(entryDefinition->month)) return 0;
        hasPrerequisite = 1;
    }
    if (entryDefinition->day != 0) {
        if (entryDefinition->day != SaveData_GetCalendarDayOfMonth(entryDefinition->day)) return 0;
        hasPrerequisite = 1;
    }
    if (entryDefinition->requiredAbilityId != 0) {
        if (UnitRoster_HasLearnedAbility(entryDefinition->requiredAbilityId, 1) == 0) return 0;
        hasPrerequisite = 1;
    }
    return hasPrerequisite == 0 ? 2 : 1;
}

BOOL MenuWidget_EntryMatchesSavedByteChoices(u32 entryId)
{
    s32 enabledChoices[6];
    MenuEntryDefinition *entryDefinition = SystemData_GetMenuEntryDefinition(entryId);
    enabledChoices[0] = entryDefinition->gridFlags.bit1;
    enabledChoices[1] = entryDefinition->gridFlags.bit2;
    enabledChoices[2] = entryDefinition->gridFlags.bit3;
    enabledChoices[3] = entryDefinition->gridFlags.bit4;
    enabledChoices[4] = entryDefinition->gridFlags.bit5;
    enabledChoices[5] = entryDefinition->gridFlags.bit6;
    return MenuWidget_EvaluateSavedByteChoices((u32 *)enabledChoices, 6) == 1;
}

#pragma opt_lifetimes off
u32 MenuWidget_ClassifyEntryListingPriority(u16 entryId)
{
    u32 priorityRuleIndex;
    MenuWidgetSavedEntryRecord *savedEntryRecord;
    MenuEntryDefinition *entryDefinition;
    const MenuWidgetListingPriorityRule *priorityRule;
    savedEntryRecord = MenuWidget_GetSavedEntryRecord(entryId);
    entryDefinition = SystemData_GetMenuEntryDefinition(entryId);
    if (entryDefinition->entryKind != 1 && entryDefinition->entryKind != 2) return 8;
    if (savedEntryRecord->state != 1 && savedEntryRecord->state != 2) goto r8;
    if (MenuWidget_EntryMatchesSavedByteChoices(entryId) != 0) goto ok;
    return 8;
r8:
    return 8;
ok:
    priorityRuleIndex = 0;
    goto cond;
body:
    priorityRule = &gMenuWidgetEntryListingPriorityRuleStorage[priorityRuleIndex];
    if (entryDefinition->entryKind == priorityRule->type) {
        if (priorityRule->ignoresSaveFlag != 0 || SaveData_GetFlag(entryId + 0x2e0) == 0) {
            if (priorityRule->elapsedDaysLimit == 0xff) goto found;
            if (savedEntryRecord->state != 2) goto found;
            if ((s32)(entryDefinition->countdownStart - savedEntryRecord->countdown) >= priorityRule->elapsedDaysLimit) goto next;
found:
            return priorityRuleIndex;
        }
    }
next:
    priorityRuleIndex = (u8)(priorityRuleIndex + 1);
cond:
    if (priorityRuleIndex < 6) goto body;
    return 7;
}
#pragma opt_lifetimes reset

void MenuWidget_CalculateEntryListingPriorityCutoff(u8 *priorityCutoffOut, s32 *cutoffQuotaOut)
{
    u8 priorityCounts[6];
    s32 entryId;
    u8 *p;
    u32 cumulativeCount, sum, priorityIndex, entryPriority;
    MI_CpuFill8(priorityCounts, 0, 6);
    entryId = 0;
    goto c0;
b0:
    entryPriority = MenuWidget_ClassifyEntryListingPriority((u16)entryId);
    entryId++;
    if (entryPriority != 7 && entryPriority != 8) priorityCounts[entryPriority]++;
c0:
    if (entryId < 0x200) goto b0;
    sum = priorityCounts[0] + priorityCounts[1];
    cumulativeCount = 0;
    *cutoffQuotaOut = cumulativeCount;
    if (sum >= 14u) {
        *priorityCutoffOut = 2;
        return;
    }
    priorityIndex = 2;
    p = priorityCounts;
    goto cond;
body:
    sum = cumulativeCount + p[priorityIndex];
    if (sum >= 14u) {
        *cutoffQuotaOut = 14 - cumulativeCount;
        goto done;
    }
    priorityIndex = (u8)(priorityIndex + 1);
    cumulativeCount = sum;
cond:
    if (priorityIndex < 6) goto body;
done:
    *priorityCutoffOut = priorityIndex;
}

u32 MenuWidget_AppendEntryPassingAdditionalFilters(u16 entryId, u32 flags, u16 *entryIds, u32 entryCount)
{
    u8 resultBuffer[0x20];
    MenuEntryDefinition *entryDefinition;
    u32 passesFilter;
    if ((flags & 0xf000000) != 0) {
        entryDefinition = SystemData_GetMenuEntryDefinition(entryId);
        passesFilter = 0;
        if (flags & 0x1000000) {
            if (MenuWidget_EntryMatchesSavedByteChoices(entryId) != 0) passesFilter = 1;
        }
        if (flags & 0x2000000) {
            if (entryDefinition->entryKind == 1) passesFilter = 1;
        }
        if (flags & 0x4000000) {
            if (entryDefinition->entryKind == 4) passesFilter = 1;
        }
        if (flags & 0x8000000) {
            MenuWidget_GetEntryResultValues(entryId, resultBuffer, 1);
            if (MenuWidget_HasEntryResultValues((MenuWidgetEntryResultValues *)resultBuffer) == 0) passesFilter = 1;
        }
        if (passesFilter == 0) return entryCount;
    }
    if (entryIds != 0) entryIds[entryCount] = entryId;
    return entryCount + 1;
}

#pragma opt_lifetimes off
u32 MenuWidget_CollectFilteredEntryIds(u32 flags, u16 *entryIds, u32 limit)
{
    u8 priorityCutoff;
    u32 cutoffQuota;
    u32 k;
    s32 i;
    u32 entryCount, j, entryPriority, m10;
    entryCount = 0;
    if (flags & 0x30) {
        MenuWidget_CalculateEntryListingPriorityCutoff(&priorityCutoff, (s32 *)&cutoffQuota);
        i = j = 0;
        k = flags & 0x20;
        m10 = flags & 0x10;
        goto c0;
b0:
        entryPriority = MenuWidget_ClassifyEntryListingPriority(i);
        if (entryPriority < priorityCutoff) {
            if (m10 != 0) entryCount = MenuWidget_AppendEntryPassingAdditionalFilters(i, flags, entryIds, entryCount);
        } else if (entryPriority == priorityCutoff) {
            if (j < cutoffQuota) {
                if (m10 != 0) entryCount = MenuWidget_AppendEntryPassingAdditionalFilters(i, flags, entryIds, entryCount);
            } else {
                if (k != 0) entryCount = MenuWidget_AppendEntryPassingAdditionalFilters(i, flags, entryIds, entryCount);
            }
            j++;
        } else if (entryPriority < 6) {
            if (k != 0) entryCount = MenuWidget_AppendEntryPassingAdditionalFilters(i, flags, entryIds, entryCount);
        } else if (entryPriority == 7) {
            if (k != 0) entryCount = MenuWidget_AppendEntryPassingAdditionalFilters(i, flags, entryIds, entryCount);
        }
        if (limit != 0) {
            if (entryCount == limit) return entryCount;
        }
        i++;
c0:
        if (i < 0x200) goto b0;
    }
    i = k = j = 0;
    goto c1;
b1:
    if (MenuWidget_MatchesEntryFilter(flags, (u16)i, j, (u16 *)j) != 0) {
        u32 x = entryCount;
        if (entryIds != 0) {
            x = k;
            goto c2;
b2:
            if (i == entryIds[x]) goto d2;
            x++;
c2:
            if (x < entryCount) goto b2;
d2:;
        }
        if (x == entryCount) entryCount = MenuWidget_AppendEntryPassingAdditionalFilters(i, flags, entryIds, entryCount);
        if (limit != 0) {
            if (entryCount == limit) return entryCount;
        }
    }
    i++;
c1:
    if (i < 0x200) goto b1;
    return entryCount;
}
#pragma opt_lifetimes reset

#pragma opt_strength_reduction off
u32 MenuWidget_ExpandEntryMappingSelector(u32 mappingSelector, u16 *locationNodeIdsOut)
{
    s32 i;
    if (mappingSelector == 0xfe) {
        i = 0;
        goto c;
b:
        locationNodeIdsOut[i] = gMenuWidgetSavedByteChoiceCodesStorage[i];
        i++;
c:
        if (i < 6) goto b;
        return 6;
    }
    locationNodeIdsOut[0] = mappingSelector;
    return 1;
}
#pragma opt_strength_reduction reset
