#include "gameplay_qol.h"

#include <stdint.h>

#include "window.h"

extern int (*khdays_route_Battle_CompareUnitOrderRecords)(khdays_ref, khdays_ref);
extern int khdays_impl_Battle_CompareUnitOrderRecords(khdays_ref, khdays_ref);
extern int Battle_IsUnitOrderEntryReady(khdays_ref);
extern int Battle_UsesAutomaticUnitCommandInput(uint32_t unit);
extern int Unit_IsEligibleForCommandLoopSelection(int32_t unit);
extern void (*khdays_route_MenuWidget_DecodeEntryResultValues)(khdays_ref, khdays_ref, int);
extern void khdays_impl_MenuWidget_DecodeEntryResultValues(khdays_ref source, khdays_ref result, int include_fourth);

/* Battle_InitializeUnitOrderRecord writes these 12-byte DS records. */
typedef struct {
    uint32_t unit;
    int16_t readiness;
    uint8_t flag_counters[3], forced, current;
} UnitOrderRecord;

_Static_assert(sizeof(UnitOrderRecord) == 12 && offsetof(UnitOrderRecord, readiness) == 4 &&
               offsetof(UnitOrderRecord, forced) == 9 && offsetof(UnitOrderRecord, current) == 10,
               "DS unit order record layout");

static int accepts_player_commands(uint32_t unit)
{
    return !Battle_UsesAutomaticUnitCommandInput(unit) &&
        Unit_IsEligibleForCommandLoopSelection(unit);
}

static int compare_with_player_initiative(khdays_ref left, khdays_ref right)
{
    if (left != right) {
        const UnitOrderRecord *a = window_host(left, sizeof(*a));
        const UnitOrderRecord *b = window_host(right, sizeof(*b));
        if (!a->current && !b->current && !a->forced && !b->forced &&
            a->readiness == b->readiness && a->unit && b->unit && a->unit != b->unit &&
            Battle_IsUnitOrderEntryReady(left)) {
            int a_manual = accepts_player_commands(a->unit);
            int b_manual = accepts_player_commands(b->unit);
            if (a_manual != b_manual)
                return a_manual ? -1 : 1;
        }
    }
    return khdays_impl_Battle_CompareUnitOrderRecords(left, right);
}

void gameplay_install_player_initiative(void)
{
    khdays_route_Battle_CompareUnitOrderRecords = compare_with_player_initiative;
}

static void decode_results_with_double_ap(khdays_ref source, khdays_ref result, int include_fourth)
{
    khdays_impl_MenuWidget_DecodeEntryResultValues(source, result, include_fourth);
    if (source && result) {
        /* MenuWidgetEntryResultValues.h2 is the base equipment AP award.
         * The USA quest data tops out at 8 here, in 10-AP units. */
        uint16_t *ap = window_host(result + 2, sizeof(*ap));
        *ap *= 2;
    }
}

void gameplay_install_double_ap(void)
{
    khdays_route_MenuWidget_DecodeEntryResultValues = decode_results_with_double_ap;
}
