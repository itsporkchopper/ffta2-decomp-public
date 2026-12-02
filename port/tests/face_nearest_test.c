#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "context.h"
#include "gameplay_qol.h"
#include "window.h"

enum {
    MANAGER = 1, ACTOR = 2, TASK = 3, REQUEST = 4, ANCHOR = 5,
    SOURCE = 0x100, FAR = 0x101, INVALID = 0x102, HIDDEN = 0x103,
    UNSEEN = 0x104, SAME_TILE = 0x105, TARGET = 0x106, ALLY = 0x107, TRANSPARENT = 0x108,
    Y = 0x800, WAIT_CAMERA = 6, STOCK_RETURN = 17,
};

struct Context { int tag; };
static Context player, different_task, *owner = &player;
static uint32_t held = Y, pressed = Y, touch_input;
static uint8_t requested = 1, anchor = 3;
static int stock_direction_calls, stock_touch_calls, wrong_context;
static int candidates_present = 1, source_has_tile = 1, is_target_visible = 1;
static void *stack[3];
static unsigned stack_count;

Context *context_current(void) { return owner; }

uint32_t Pad_GetPressed(void) { return pressed; }
uint32_t Pad_GetHeld(void) { return held; }

void *window_host(khdays_ref address, size_t size)
{
    assert(address == REQUEST && size == 1);
    return &requested;
}

khdays_ref khdays_reference(const void *host)
{
    assert(stack_count < 3);
    stack[stack_count++] = (void *)host;
    return 0x200 + stack_count - 1;
}

static void *guest(khdays_ref reference)
{
    assert(reference >= 0x200 && reference - 0x200 < stack_count);
    return stack[reference - 0x200];
}

khdays_ref UnitActor_GetUnit(khdays_ref actor)
{
    assert(actor == ACTOR);
    return SOURCE;
}

void UnitActor_GetTilePosition(khdays_ref actor, khdays_ref x, khdays_ref y)
{
    assert(actor == ACTOR);
    *(uint8_t *)guest(x) = source_has_tile ? 4 : UINT8_MAX;
    *(uint8_t *)guest(y) = 7;
}

int UnitList_CollectUnits(uint32_t filter, uint32_t argument, khdays_ref units, int limit)
{
    assert(filter == 5 && !argument && limit == 18);
    const khdays_ref candidates[] = {SOURCE, FAR, INVALID, HIDDEN, UNSEEN, SAME_TILE, TARGET, ALLY, TRANSPARENT};
    memcpy(guest(units), candidates, sizeof(candidates));
    return candidates_present ? sizeof(candidates) / sizeof(*candidates) : 0;
}

int Unit_AreOnOpposingSides(khdays_ref source, khdays_ref target)
{
    assert(source == SOURCE);
    return target != SOURCE && target != ALLY;
}

int Unit_PassesObserverHiddenStateFilter(khdays_ref source, khdays_ref target)
{
    assert(source == SOURCE && target != SOURCE && target != ALLY);
    return target != HIDDEN;
}

int UnitActor_IsVisibleByUnit(khdays_ref unit)
{
    return unit != UNSEEN && (unit != TARGET || is_target_visible);
}

uint32_t UnitActor_GetAlphaByUnit(khdays_ref unit)
{
    return unit == TRANSPARENT ? 0 : 31;
}

int Unit_GetBattleSlotProperty(khdays_ref unit, uint32_t property)
{
    assert(unit != SOURCE && unit != ALLY && unit != HIDDEN && unit != UNSEEN && unit != TRANSPARENT);
    assert(property == 0x2e || property == 0x2f);
    static const int positions[][2] = {{0, 0}, {0, 0}, {255, 7}, {4, 6},
                                        {3, 7}, {4, 7}, {9, 4}, {4, 8}};
    return positions[unit - SOURCE][property - 0x2e];
}

int Dir_FromDelta(int x, int y)
{
    assert(x || y);
    return abs(x) > abs(y) ? (x > 0 ? 2 : 1) : (y < 0 ? 3 : 0);
}

uint32_t khdays_impl_Battle_ApplyDirectionTouchInput(uint32_t fallback, khdays_ref actor,
                                                    khdays_ref request, khdays_ref touch_anchor)
{
    assert(request == REQUEST && touch_anchor == ANCHOR);
    ++stock_touch_calls;
    if (touch_input)
        requested = 0;
    return touch_input ? touch_input : fallback;
}

uint32_t (*khdays_route_Battle_ApplyDirectionTouchInput)(uint32_t, khdays_ref, khdays_ref, khdays_ref) =
    khdays_impl_Battle_ApplyDirectionTouchInput;

uint32_t khdays_impl_Battle_RunUnitDirectionSelection(uint32_t manager, khdays_ref actor, uint32_t camera,
                                                     uint32_t cancel, uint32_t show_unit, khdays_ref task)
{
    assert(manager == MANAGER && actor == ACTOR && cancel == 1 && task == TASK);
    ++stock_direction_calls;
    if (wrong_context)
        owner = &different_task;
    uint32_t mask = khdays_route_Battle_ApplyDirectionTouchInput(0, actor, REQUEST, ANCHOR);
    assert(mask == touch_input);
    owner = &player;
    return STOCK_RETURN;
}

uint32_t (*khdays_route_Battle_RunUnitDirectionSelection)(uint32_t, khdays_ref, uint32_t, uint32_t, uint32_t, khdays_ref) =
    khdays_impl_Battle_RunUnitDirectionSelection;

static void run(uint32_t camera, uint32_t show_unit, uint8_t expected)
{
    stack_count = 0;
    requested = 1;
    int old_outer = stock_direction_calls, old_touch = stock_touch_calls;
    assert(khdays_route_Battle_RunUnitDirectionSelection(MANAGER, ACTOR, camera, 1, show_unit, TASK) == STOCK_RETURN);
    assert(stock_direction_calls == old_outer + 1 && stock_touch_calls == old_touch + 1);
    assert(requested == expected && anchor == 3);
}

int main(void)
{
    run(WAIT_CAMERA, 1, 1);
    gameplay_install_face_nearest_enemy();
    run(WAIT_CAMERA, 1, 2);
    run(0, 0, 1);
    run(WAIT_CAMERA, 0, 1);
    run(0, 1, 1);

    requested = 1;
    assert(khdays_route_Battle_ApplyDirectionTouchInput(0, ACTOR, REQUEST, ANCHOR) == 0);
    assert(requested == 1);

    wrong_context = 1;
    run(WAIT_CAMERA, 1, 1);
    wrong_context = 0;
    touch_input = 1;
    run(WAIT_CAMERA, 1, 0);
    touch_input = 0;

    pressed = 0;
    run(WAIT_CAMERA, 1, 1);
    pressed = Y;
    held = Y | 1;
    run(WAIT_CAMERA, 1, 1);
    held = Y;

    candidates_present = 0;
    run(WAIT_CAMERA, 1, 1);
    candidates_present = 1;
    source_has_tile = 0;
    run(WAIT_CAMERA, 1, 1);
    source_has_tile = 1;
    is_target_visible = 0;
    run(WAIT_CAMERA, 1, 3);
    puts("Face nearest enemy: OK");
    return 0;
}
