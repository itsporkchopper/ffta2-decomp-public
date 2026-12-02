#include "gameplay_qol.h"

#include <stdint.h>

#include "window.h"

extern void (*khdays_route_ClanPub_HandleUnitScrollInput)(khdays_ref pub);
extern void khdays_impl_ClanPub_HandleUnitScrollInput(khdays_ref pub);
extern uint32_t (*khdays_route_ClanPub_CalculateLeadSlotEvaluationValue)(khdays_ref, uint32_t);
extern uint32_t (*khdays_route_ClanPub_CalculateMemberSlotEvaluationValue)(khdays_ref, uint32_t);
extern uint32_t Pad_GetPressed(void);
extern uint32_t Pad_GetHeld(void);
extern khdays_ref ClanPub_GetSelectedEntry(khdays_ref pub);
extern int ClanPub_HasValueInOtherEntries(khdays_ref unit);
extern int MenuWidget_IsEntryDispatchAllowed(uint32_t entry);
extern int MenuWidget_IsEntryInStatesFiveSixEightTenToTwelveOrFourteen(uint32_t entry);
extern int UnitList_CollectUnits(uint32_t mode, uint32_t argument, khdays_ref units, int max);
extern float ClanPub_CalculateBaseSlotEvaluationValue(khdays_ref unit);
extern float ClanPub_GetEvaluationGroupMultiplier(khdays_ref unit, uint32_t entry, int lead);
extern void ClanPub_BuildEntryEvaluationThresholds(khdays_ref thresholds, uint32_t entry);
extern int ClanPub_AreSlotThresholdsMet(khdays_ref slot, khdays_ref thresholds);
extern int ClanPub_DoesLeadSlotMeetScaledEntryThreshold(khdays_ref slot, uint32_t entry);
extern uint32_t _fmul(uint32_t left, uint32_t right);
extern uint32_t _ffixu(uint32_t value);
extern int MenuGraphics_IsSubDisplayStateSeven(void);
extern int MenuGraphics_GetUnitStripState(void);
extern khdays_ref MenuGraphics_GetSelectedUnit(void);
extern int MenuGraphics_RequestUnitSelection(khdays_ref unit);

enum {
    SELECT_BUTTON = 4, ASSIGNMENT_LIST = 5, CLAN_PUB_STATE = 0x7c,
    CLAN_PUB_FLAGS = 0xa8,
    UNIT_SELECTION_RETRY = 1 << 3, NO_ROSTER_UNITS = 1 << 5,
    STRIP_MODE = 0x02130be6, STRIP_UNITS = 0x02130c04, STRIP_COUNT = 0x02130c7c,
    DISPATCH_STRIP = 2, STRIP_READY = 1, AVAILABLE_DISPATCH_ROSTER = 7,
    DISPATCH_SLOT_COUNT = 6, ROSTER_CAPACITY = 24,
};

typedef struct {
    uint16_t id;
    uint8_t padding[6];
    khdays_ref slots[DISPATCH_SLOT_COUNT];
} DispatchEntryPrefix;

typedef struct {
    khdays_ref unit;
    uint32_t lead_ratio;
    uint8_t value, lead_comparison, member_comparison, code;
} DispatchLeadEvaluation;

_Static_assert(sizeof(DispatchEntryPrefix) == 0x20 && offsetof(DispatchEntryPrefix, slots) == 8,
               "DS Clan Pub entry prefix layout");
_Static_assert(sizeof(DispatchLeadEvaluation) == 0x0c && offsetof(DispatchLeadEvaluation, value) == 8,
               "DS Clan Pub slot evaluation layout");

static uint8_t read_byte(khdays_ref address)
{
    return *(const uint8_t *)window_host(address, 1);
}

static int contains_unit(const khdays_ref *units, unsigned count, khdays_ref unit)
{
    for (unsigned i = 0; i < count; ++i) {
        if (units[i] == unit)
            return 1;
    }
    return 0;
}

static uint32_t dispatch_slot_value(khdays_ref unit, uint32_t entry, int lead)
{
    if (!unit || entry >= 0x200)
        return 0;

    /* The soft-float helpers take the binary32 words. */
    uint32_t base = khdays_f2u(ClanPub_CalculateBaseSlotEvaluationValue(unit));
    uint32_t multiplier = khdays_f2u(ClanPub_GetEvaluationGroupMultiplier(unit, entry, lead));
    return _ffixu(_fmul(base, multiplier));
}

static uint32_t lead_slot_value(khdays_ref unit, uint32_t entry)
{
    return dispatch_slot_value(unit, entry, 1);
}

static uint32_t member_slot_value(khdays_ref unit, uint32_t entry)
{
    return dispatch_slot_value(unit, entry, 0);
}

static khdays_ref best_dispatch_lead(const DispatchEntryPrefix *entry)
{
    unsigned strip_count = read_byte(STRIP_COUNT);
    if (!strip_count || strip_count > ROSTER_CAPACITY)
        return 0;

    khdays_ref available[ROSTER_CAPACITY];
    int available_count = UnitList_CollectUnits(AVAILABLE_DISPATCH_ROSTER, 0,
                                                khdays_reference(available), ROSTER_CAPACITY);
    if (available_count <= 0 || available_count > ROSTER_CAPACITY)
        return 0;

    const khdays_ref *strip = window_host(STRIP_UNITS, strip_count * sizeof(*strip));
    uint16_t thresholds[4] = {0};
    khdays_ref thresholds_ref = khdays_reference(thresholds);
    ClanPub_BuildEntryEvaluationThresholds(thresholds_ref, entry->id);
    DispatchLeadEvaluation evaluation = {0};
    khdays_ref evaluation_ref = khdays_reference(&evaluation);
    khdays_ref best = 0;
    uint8_t best_code = UINT8_MAX, best_value = 0;
    for (unsigned i = 0; i < strip_count; ++i) {
        khdays_ref unit = strip[i];
        if (!unit || !contains_unit(available, available_count, unit) ||
            contains_unit(entry->slots, DISPATCH_SLOT_COUNT, unit) ||
            ClanPub_HasValueInOtherEntries(unit))
            continue;

        evaluation.unit = unit;
        evaluation.value = lead_slot_value(unit, entry->id);
        int meets_clan = ClanPub_AreSlotThresholdsMet(evaluation_ref, thresholds_ref) != 0;
        int meets_rank = ClanPub_DoesLeadSlotMeetScaledEntryThreshold(evaluation_ref, entry->id) != 0;
        uint8_t code = 2 - meets_clan - meets_rank;
        if (code < best_code || (code == best_code && evaluation.value > best_value)) {
            best = unit;
            best_code = code;
            best_value = evaluation.value;
        }
    }
    return best;
}

static void suggest_dispatch_lead(khdays_ref pub)
{
    khdays_impl_ClanPub_HandleUnitScrollInput(pub);
    if (Pad_GetPressed() != SELECT_BUTTON || Pad_GetHeld() != SELECT_BUTTON ||
        read_byte(pub + CLAN_PUB_STATE) != ASSIGNMENT_LIST)
        return;

    const uint32_t *flags = window_host(pub + CLAN_PUB_FLAGS, sizeof(*flags));
    if ((*flags & (NO_ROSTER_UNITS | UNIT_SELECTION_RETRY)) ||
        !MenuGraphics_IsSubDisplayStateSeven() || MenuGraphics_GetUnitStripState() != STRIP_READY ||
        read_byte(STRIP_MODE) != DISPATCH_STRIP)
        return;

    khdays_ref selected = ClanPub_GetSelectedEntry(pub);
    if (!selected)
        return;
    const DispatchEntryPrefix *entry = window_host(selected, sizeof(*entry));
    if (!entry->id || entry->slots[0] || !MenuWidget_IsEntryDispatchAllowed(entry->id) ||
        MenuWidget_IsEntryInStatesFiveSixEightTenToTwelveOrFourteen(entry->id))
        return;

    khdays_ref unit = best_dispatch_lead(entry);
    if (unit && unit != MenuGraphics_GetSelectedUnit())
        MenuGraphics_RequestUnitSelection(unit);
}

void gameplay_install_suggest_dispatch_lead(void)
{
    khdays_route_ClanPub_HandleUnitScrollInput = suggest_dispatch_lead;
}

void gameplay_install_accurate_dispatch_scoring(void)
{
    khdays_route_ClanPub_CalculateLeadSlotEvaluationValue = lead_slot_value;
    khdays_route_ClanPub_CalculateMemberSlotEvaluationValue = member_slot_value;
}
