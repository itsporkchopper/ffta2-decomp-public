#include "equipment_learning.h"
#include "gameplay_qol.h"

typedef uint32_t RankedCandidate(khdays_ref, khdays_ref, int, int, int);
typedef uint32_t EquipmentCheck(uint32_t, uint32_t, uint32_t, uint32_t, khdays_ref, uint32_t, int);

extern RankedCandidate *khdays_route_PartyMenu_SelectRankedEquipmentCandidate;
extern RankedCandidate khdays_impl_PartyMenu_SelectRankedEquipmentCandidate;
extern EquipmentCheck *khdays_route_Unit_CheckEquipmentForTemplateAndType;
extern EquipmentCheck khdays_impl_Unit_CheckEquipmentForTemplateAndType;
extern uint32_t Pad_GetHeld(void);

enum { EQUIPMENT_SLOTS = 5, INVALID_EQUIPMENT = 1, SELECT_BUTTON = 4 };

typedef struct {
    khdays_ref unit, equipment;
    int slot;
} TrainingSelection;

/* The stock ranked selector checks candidate slots synchronously. */
static const TrainingSelection *active_selection;

static uint32_t check_training_candidate(uint32_t template_id, uint32_t job, uint32_t permissions,
                                          uint32_t support, khdays_ref equipment, uint32_t mask, int slot)
{
    uint32_t result = khdays_impl_Unit_CheckEquipmentForTemplateAndType(template_id, job, permissions,
                                                                       support, equipment, mask, slot);
    if (result || !active_selection || equipment != active_selection->equipment ||
        mask || (int8_t)slot != active_selection->slot)
        return result;

    const uint16_t *item = window_host(equipment + active_selection->slot * sizeof(*item), sizeof(*item));
    return equipment_teaches_started_ability(active_selection->unit, *item) ? result : INVALID_EQUIPMENT;
}

static uint32_t select_ranked_training_candidate(khdays_ref unit, khdays_ref equipment,
                                                  int min_category, int max_category, int slot)
{
    if (!unit || !equipment || slot < 0 || slot >= EQUIPMENT_SLOTS || (Pad_GetHeld() & SELECT_BUTTON))
        return khdays_impl_PartyMenu_SelectRankedEquipmentCandidate(unit, equipment, min_category, max_category, slot);

    uint16_t *item = window_host(equipment + slot * sizeof(*item), sizeof(*item));
    uint16_t original_item = *item;
    const TrainingSelection selection = {unit, equipment, slot};
    const TrainingSelection *previous_selection = active_selection;

    active_selection = &selection;
    uint32_t candidate = khdays_impl_PartyMenu_SelectRankedEquipmentCandidate(unit, equipment,
                                                                             min_category, max_category, slot);
    if (!candidate) {
        /* Stock writes trial items to this slot during ranking. */
        *item = original_item;
        active_selection = NULL;
        candidate = khdays_impl_PartyMenu_SelectRankedEquipmentCandidate(unit, equipment,
                                                                        min_category, max_category, slot);
    }
    active_selection = previous_selection;
    return candidate;
}

void gameplay_install_optimize_for_ability_training(void)
{
    khdays_route_Unit_CheckEquipmentForTemplateAndType = check_training_candidate;
    khdays_route_PartyMenu_SelectRankedEquipmentCandidate = select_ranked_training_candidate;
}
