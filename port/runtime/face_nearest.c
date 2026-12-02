#include "gameplay_qol.h"

#include <stdint.h>
#include <stdlib.h>

#include "context.h"
#include "window.h"

extern uint32_t (*khdays_route_Battle_RunUnitDirectionSelection)(uint32_t, khdays_ref, uint32_t,
                                                                uint32_t, uint32_t, khdays_ref);
extern uint32_t khdays_impl_Battle_RunUnitDirectionSelection(uint32_t manager, khdays_ref actor, uint32_t camera,
                                                             uint32_t cancel, uint32_t show_unit, khdays_ref task);
extern uint32_t (*khdays_route_Battle_ApplyDirectionTouchInput)(uint32_t, khdays_ref, khdays_ref, khdays_ref);
extern uint32_t khdays_impl_Battle_ApplyDirectionTouchInput(uint32_t fallback, khdays_ref actor,
                                                            khdays_ref requested, khdays_ref touch_anchor);
extern uint32_t Pad_GetPressed(void);
extern uint32_t Pad_GetHeld(void);
extern khdays_ref UnitActor_GetUnit(khdays_ref actor);
extern void UnitActor_GetTilePosition(khdays_ref actor, khdays_ref x, khdays_ref y);
extern int UnitList_CollectUnits(uint32_t mode, uint32_t argument, khdays_ref units, int max);
extern int Unit_AreOnOpposingSides(khdays_ref source, khdays_ref target);
extern int Unit_PassesObserverHiddenStateFilter(khdays_ref source, khdays_ref target);
extern int UnitActor_IsVisibleByUnit(khdays_ref unit);
extern uint32_t UnitActor_GetAlphaByUnit(khdays_ref unit);
extern int Unit_GetBattleSlotProperty(khdays_ref unit, uint32_t property);
extern int Dir_FromDelta(int x, int y);

enum {
    Y_BUTTON = 0x800, WAIT_CAMERA = 6, NON_KO_UNITS = 5, BATTLE_SLOT_COUNT = 18,
    TILE_X = 0x2e, TILE_Y = 0x2f, NO_DIRECTION = -1,
};

typedef struct {
    Context *owner;
    khdays_ref actor;
} FacingPicker;

static FacingPicker wait_picker;

static int nearest_enemy_direction(khdays_ref actor)
{
    khdays_ref acting_unit = UnitActor_GetUnit(actor);
    uint8_t x = UINT8_MAX, y = UINT8_MAX;
    UnitActor_GetTilePosition(actor, khdays_reference(&x), khdays_reference(&y));
    if (!acting_unit || x == UINT8_MAX || y == UINT8_MAX)
        return NO_DIRECTION;

    khdays_ref units[BATTLE_SLOT_COUNT];
    int count = UnitList_CollectUnits(NON_KO_UNITS, 0, khdays_reference(units), BATTLE_SLOT_COUNT);
    if (count <= 0 || count > BATTLE_SLOT_COUNT)
        return NO_DIRECTION;
    int best_distance = 2 * UINT8_MAX;
    int direction = NO_DIRECTION;
    for (int i = 0; i < count; ++i) {
        khdays_ref target = units[i];
        if (!Unit_AreOnOpposingSides(acting_unit, target) ||
            !Unit_PassesObserverHiddenStateFilter(acting_unit, target) ||
            !UnitActor_IsVisibleByUnit(target) || !UnitActor_GetAlphaByUnit(target))
            continue;

        int target_x = Unit_GetBattleSlotProperty(target, TILE_X);
        int target_y = Unit_GetBattleSlotProperty(target, TILE_Y);
        if ((unsigned)target_x >= UINT8_MAX || (unsigned)target_y >= UINT8_MAX)
            continue;

        int dx = target_x - x, dy = target_y - y;
        int distance = abs(dx) + abs(dy);
        if (distance && distance < best_distance) {
            best_distance = distance;
            direction = Dir_FromDelta(dx, dy);
        }
    }
    return direction;
}

static uint32_t run_wait_facing_picker(uint32_t manager, khdays_ref actor, uint32_t camera,
                                       uint32_t cancel, uint32_t show_unit, khdays_ref task)
{
    /* The battle command script opens this picker with camera 6 and the unit window on.
     * Deployment uses the same stock routine with camera 0 and the window off. */
    if (camera != WAIT_CAMERA || show_unit != 1 || !actor)
        return khdays_impl_Battle_RunUnitDirectionSelection(manager, actor, camera, cancel, show_unit, task);

    Context *owner = context_current();
    wait_picker = (FacingPicker){owner, actor};
    uint32_t result = khdays_impl_Battle_RunUnitDirectionSelection(manager, actor, camera, cancel, show_unit, task);
    if (wait_picker.owner == owner && wait_picker.actor == actor)
        wait_picker = (FacingPicker){0};
    return result;
}

static uint32_t apply_facing_input(uint32_t fallback, khdays_ref actor, khdays_ref requested, khdays_ref touch_anchor)
{
    uint32_t mask = khdays_impl_Battle_ApplyDirectionTouchInput(fallback, actor, requested, touch_anchor);
    if (!mask && wait_picker.actor == actor && actor && wait_picker.owner == context_current() &&
        Pad_GetPressed() == Y_BUTTON && Pad_GetHeld() == Y_BUTTON) {
        int direction = nearest_enemy_direction(actor);
        if (direction != NO_DIRECTION)
            *(uint8_t *)window_host(requested, 1) = direction;
    }
    return mask;
}

void gameplay_install_face_nearest_enemy(void)
{
    khdays_route_Battle_RunUnitDirectionSelection = run_wait_facing_picker;
    khdays_route_Battle_ApplyDirectionTouchInput = apply_facing_input;
}
