#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "gameplay_qol.h"
#include "window.h"

enum {
    CLAN_PUB = 0x1000, ENTRY = 0x2000, STRIP_MODE = 0x02130be6,
    STRIP_UNITS = 0x02130c04, STRIP_COUNT = 0x02130c7c,
    SELECT = 4, READY = 1, DISPATCH_MODE = 2, QUEST = 59,
    WEAK = 0x101, STRONG = 0x102, BUSY = 0x103, OTHER_DRAFT = 0x104,
    THIS_DRAFT = 0x105, NOT_ON_STRIP = 0x106,
};

static uint8_t window[0x2e0], entry[0x7c], strip_mode = DISPATCH_MODE, strip_count = 5;
static khdays_ref strip[] = {WEAK, STRONG, BUSY, OTHER_DRAFT, THIS_DRAFT};
static khdays_ref roster[] = {WEAK, STRONG, OTHER_DRAFT, THIS_DRAFT, NOT_ON_STRIP};
static int roster_count = 5;
static uint32_t pressed = SELECT, held = SELECT;
static khdays_ref current = WEAK, requested;
static int stock_calls, evaluations, ready = READY, sub_display_ready = 1, selected_row = 1;
static int dispatch_allowed = 1, excluded, request_result = 1;
static uint8_t weak_grade = 1, weak_score = 80, strong_grade = 0, strong_score = 40;
static const void *guest_stack[4];
static int stack_refs;

static uint32_t stock_slot_value(khdays_ref unit, uint32_t quest)
{
    assert(unit == WEAK && quest == QUEST);
    return 123;
}

uint32_t (*khdays_route_ClanPub_CalculateLeadSlotEvaluationValue)(khdays_ref, uint32_t) = stock_slot_value;
uint32_t (*khdays_route_ClanPub_CalculateMemberSlotEvaluationValue)(khdays_ref, uint32_t) = stock_slot_value;

void *window_host(khdays_ref address, size_t length)
{
    if (address >= CLAN_PUB && address + length <= CLAN_PUB + sizeof(window))
        return window + (address - CLAN_PUB);
    if (address >= ENTRY && address + length <= ENTRY + sizeof(entry))
        return entry + (address - ENTRY);
    if (address == STRIP_MODE && length == 1)
        return &strip_mode;
    if (address == STRIP_COUNT && length == 1)
        return &strip_count;
    assert(address == STRIP_UNITS && length == sizeof(strip));
    return strip;
}

khdays_ref khdays_reference(const void *host)
{
    assert(stack_refs < 4);
    guest_stack[stack_refs++] = host;
    return stack_refs;
}

static void store_word(khdays_ref address, uint32_t value)
{
    memcpy(window_host(address, sizeof(value)), &value, sizeof(value));
}

static uint32_t load_word(khdays_ref address)
{
    uint32_t value;
    memcpy(&value, window_host(address, sizeof(value)), sizeof(value));
    return value;
}

uint32_t Pad_GetPressed(void) { return pressed; }
uint32_t Pad_GetHeld(void) { return held; }
int MenuGraphics_IsSubDisplayStateSeven(void) { return sub_display_ready; }
int MenuGraphics_GetUnitStripState(void) { return ready; }
khdays_ref MenuGraphics_GetSelectedUnit(void) { return current; }

int MenuGraphics_RequestUnitSelection(khdays_ref unit)
{
    assert(unit != current);
    requested = unit;
    return request_result;
}

khdays_ref ClanPub_GetSelectedEntry(khdays_ref pub)
{
    assert(pub == CLAN_PUB);
    return selected_row ? ENTRY : 0;
}

int MenuWidget_IsEntryDispatchAllowed(uint32_t quest)
{
    assert(quest == QUEST);
    return dispatch_allowed;
}

int MenuWidget_IsEntryInStatesFiveSixEightTenToTwelveOrFourteen(uint32_t quest)
{
    assert(quest == QUEST);
    return excluded;
}

int ClanPub_HasValueInOtherEntries(khdays_ref unit)
{
    return unit == OTHER_DRAFT;
}

int UnitList_CollectUnits(uint32_t filter, uint32_t argument, khdays_ref output, int limit)
{
    assert(filter == 7 && !argument && limit == 24 && output >= 1 && output <= stack_refs);
    memcpy((void *)guest_stack[output - 1], roster, (size_t)roster_count * sizeof(*roster));
    return roster_count;
}

float ClanPub_CalculateBaseSlotEvaluationValue(khdays_ref unit)
{
    assert(unit == WEAK || unit == STRONG);
    ++evaluations;
    return unit == WEAK ? weak_score : strong_score;
}

float ClanPub_GetEvaluationGroupMultiplier(khdays_ref unit, uint32_t quest, int lead)
{
    assert((unit == WEAK || unit == STRONG) && quest == QUEST && (lead == 0 || lead == 1));
    return lead ? 1.0f : 0.5f;
}

uint32_t _fmul(uint32_t left, uint32_t right)
{
    return khdays_f2u(khdays_u2f(left) * khdays_u2f(right));
}

uint32_t _ffixu(uint32_t value)
{
    return (uint32_t)khdays_u2f(value);
}

void ClanPub_BuildEntryEvaluationThresholds(khdays_ref thresholds, uint32_t quest)
{
    assert(quest == QUEST && thresholds >= 1 && thresholds <= stack_refs);
    uint16_t *counts = (void *)guest_stack[thresholds - 1];
    counts[0] = 7;
}

static int grade_for_slot(khdays_ref slot)
{
    assert(slot >= 1 && slot <= stack_refs);
    const uint8_t *bytes = guest_stack[slot - 1];
    khdays_ref unit;
    memcpy(&unit, bytes, sizeof(unit));
    assert(unit == WEAK || unit == STRONG);
    assert(bytes[8] == (unit == WEAK ? weak_score : strong_score));
    return unit == WEAK ? weak_grade : strong_grade;
}

int ClanPub_AreSlotThresholdsMet(khdays_ref slot, khdays_ref thresholds)
{
    assert(thresholds >= 1 && thresholds <= stack_refs);
    const uint16_t *counts = guest_stack[thresholds - 1];
    assert(counts[0] == 7);
    return grade_for_slot(slot) < 2;
}

int ClanPub_DoesLeadSlotMeetScaledEntryThreshold(khdays_ref slot, uint32_t quest)
{
    assert(quest == QUEST);
    return grade_for_slot(slot) == 0;
}

void khdays_impl_ClanPub_HandleUnitScrollInput(khdays_ref pub)
{
    assert(pub == CLAN_PUB);
    ++stock_calls;
}

void (*khdays_route_ClanPub_HandleUnitScrollInput)(khdays_ref) = khdays_impl_ClanPub_HandleUnitScrollInput;

static void check(khdays_ref expected, int evaluated)
{
    uint8_t original[sizeof(entry)];
    memcpy(original, entry, sizeof(entry));
    evaluations = 0;
    stack_refs = 0;
    requested = 0;
    int before = stock_calls;
    khdays_route_ClanPub_HandleUnitScrollInput(CLAN_PUB);
    assert(stock_calls == before + 1 && requested == expected && evaluations == evaluated);
    assert(!memcmp(original, entry, sizeof(entry)));
}

int main(void)
{
    window[0x7c] = 5;
    entry[0] = QUEST;
    store_word(ENTRY + 0x0c, THIS_DRAFT);
    check(0, 0);
    gameplay_install_suggest_dispatch_lead();

    check(STRONG, 2);
    current = STRONG;
    check(0, 2);
    weak_grade = strong_grade;
    check(WEAK, 2);
    strong_score = weak_score;
    check(WEAK, 2);

    request_result = 0;
    store_word(CLAN_PUB + 0xa8, 0x100);
    check(WEAK, 2);
    assert(load_word(CLAN_PUB + 0xa8) == 0x100 && load_word(CLAN_PUB + 0x2bc) == 0);
    store_word(CLAN_PUB + 0xa8, 0x108);
    check(0, 0);
    store_word(CLAN_PUB + 0xa8, 0x120);
    check(0, 0);
    store_word(CLAN_PUB + 0xa8, 0);

    store_word(ENTRY + 8, STRONG);
    check(0, 0);
    store_word(ENTRY + 8, 0);
    roster_count = 0;
    check(0, 0);
    roster_count = 5;
    excluded = 1;
    check(0, 0);
    excluded = 0;
    dispatch_allowed = 0;
    check(0, 0);
    dispatch_allowed = 1;
    selected_row = 0;
    check(0, 0);
    selected_row = 1;

    window[0x7c] = 6;
    check(0, 0);
    window[0x7c] = 5;
    sub_display_ready = 0;
    check(0, 0);
    sub_display_ready = 1;
    ready = 0;
    check(0, 0);
    ready = READY;
    strip_mode = 1;
    check(0, 0);
    strip_mode = DISPATCH_MODE;
    held = SELECT | 0x100;
    check(0, 0);
    pressed = held = 0x100;
    check(0, 0);
    assert(khdays_route_ClanPub_CalculateLeadSlotEvaluationValue(WEAK, QUEST) == 123);
    assert(khdays_route_ClanPub_CalculateMemberSlotEvaluationValue(WEAK, QUEST) == 123);
    gameplay_install_accurate_dispatch_scoring();
    assert(khdays_route_ClanPub_CalculateLeadSlotEvaluationValue(WEAK, QUEST) == weak_score);
    assert(khdays_route_ClanPub_CalculateMemberSlotEvaluationValue(WEAK, QUEST) == weak_score / 2);
    assert(!khdays_route_ClanPub_CalculateLeadSlotEvaluationValue(0, QUEST));
    assert(!khdays_route_ClanPub_CalculateMemberSlotEvaluationValue(0, QUEST));
    assert(!khdays_route_ClanPub_CalculateLeadSlotEvaluationValue(WEAK, 0x200));
    assert(!khdays_route_ClanPub_CalculateMemberSlotEvaluationValue(WEAK, 0x200));
    puts("Suggest dispatch lead and accurate scoring: OK");
    return 0;
}
