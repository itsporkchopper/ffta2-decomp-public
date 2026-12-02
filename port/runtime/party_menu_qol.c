#include "equipment_learning.h"
#include "gameplay_qol.h"

#include <stdint.h>

#include "window.h"

extern void (*khdays_route_PartyMenu_UpdateChoiceAvailability)(khdays_ref);
extern void khdays_impl_PartyMenu_UpdateChoiceAvailability(khdays_ref context);
extern unsigned int PartyMenu_GetEntryMode(void);
extern uint32_t Unit_GetProperty(khdays_ref unit, int property);
extern khdays_ref Obj_FindById(int menu_id);
extern void Obj_SetChoiceDisabled(khdays_ref menu, uint32_t row, int disabled);

enum {
    ORDINARY_PARTY_MENU = 0, ROSTER_REPLACEMENT = 2, DISMISS_ACTION = 8, REPLACE_ACTION = 12,
    DISPATCH_PROTECTION = 1, TRAINING_PROTECTION = 2,
    UNIT_FLAGS = 8, CURRENT_ASSIGNMENT = 0x12, DISPATCHED = 0x0200, EQUIPPED_ABILITIES = 0x26,
};

static unsigned dismissal_rules;

static int has_unfinished_training(khdays_ref unit)
{
    khdays_ref abilities = Unit_GetProperty(unit, EQUIPPED_ABILITIES);
    if (!abilities)
        return 0;

    /* The two equipped ability IDs precede the persistent AP bytes. */
    const uint8_t *progress = window_host(abilities + 4, UNIT_ABILITY_PROGRESS_BYTES);
    for (unsigned i = 0; i < UNIT_ABILITY_PROGRESS_BYTES; ++i) {
        if (progress[i] && !(progress[i] & ABILITY_MASTERY_BIT))
            return 1;
    }
    return 0;
}

static void disable_dismissal_choice(int menu_id, uint16_t action)
{
    khdays_ref menu = Obj_FindById(menu_id);
    /* A DS ObjListWindow has kind 2 and up to 128 choice rows. */
    if (!menu || *(const int32_t *)window_host(menu + 0x0c, 4) != 2)
        return;
    unsigned count = *(const uint8_t *)window_host(menu + 0x68c, 1);
    if (!count || count > 128)
        return;
    const uint16_t *actions = window_host(menu + 0x69c, count * sizeof(*actions));
    for (unsigned row = 0; row < count; ++row) {
        if (actions[row] == action) {
            Obj_SetChoiceDisabled(menu, row, 1);
            return;
        }
    }
}

static void apply_dismissal_protection(khdays_ref context)
{
    khdays_impl_PartyMenu_UpdateChoiceAvailability(context);

    /* Read the active list and selected entry from the DS PartyMenuContext. */
    int32_t menu_id = *(const int32_t *)window_host(context + 0xcc, 4);
    if (menu_id < 0)
        return;
    unsigned int mode = PartyMenu_GetEntryMode();
    if (mode != ORDINARY_PARTY_MENU && mode != ROSTER_REPLACEMENT)
        return;
    khdays_ref entry = *(const khdays_ref *)window_host(context + 0x6c, 4);
    if (!entry)
        return;
    khdays_ref unit = *(const khdays_ref *)window_host(entry, 4);
    if (!unit)
        return;

    if (((dismissal_rules & DISPATCH_PROTECTION) && (Unit_GetProperty(unit, UNIT_FLAGS) & DISPATCHED) &&
         Unit_GetProperty(unit, CURRENT_ASSIGNMENT)) ||
        ((dismissal_rules & TRAINING_PROTECTION) && mode == ORDINARY_PARTY_MENU && has_unfinished_training(unit)))
        disable_dismissal_choice(menu_id, mode == ORDINARY_PARTY_MENU ? DISMISS_ACTION : REPLACE_ACTION);
}

void gameplay_install_protect_dispatched_units(void)
{
    dismissal_rules |= DISPATCH_PROTECTION;
    khdays_route_PartyMenu_UpdateChoiceAvailability = apply_dismissal_protection;
}

void gameplay_install_protect_training_units(void)
{
    dismissal_rules |= TRAINING_PROTECTION;
    khdays_route_PartyMenu_UpdateChoiceAvailability = apply_dismissal_protection;
}
