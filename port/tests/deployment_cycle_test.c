#include <assert.h>
#include <stdint.h>
#include <stdio.h>

#include "gameplay_qol.h"
#include "window.h"

enum {
    BUILTIN = 0x126, VM = 24, SCROLL_MASK_FORMAT = 0x0211c580, STRIP_MODE = 0x02130be6,
    STRIP_FLAGS = 0x02130d74, BATTLE = 0x500, BATTLE_VM = BATTLE + 0xc910, SELECT = 4, R = 0x100, L = 0x200,
    CURRENT = 0x210, UNPLACED = 0x340, FIRST_UNPLACED = 0x450,
};

static int scene = 2, submode, subdisplay = 1, strip_state = 1;
static khdays_ref battle = BATTLE, battle_vm = VM;
static uint8_t mode = 1;
static uint32_t flags = 0x10, held = SELECT, pressed = SELECT, repeated, touch;
static uint32_t current = CURRENT, candidate = UNPLACED;
static uint32_t requested;
static int calls, argument_reads, searches, requests;
static const void *refs[8];
static unsigned ref_count;

khdays_ref khdays_reference(const void *p)
{
    assert(ref_count < 8);
    refs[ref_count] = p;
    return 100 + ref_count++;
}

void *window_host(khdays_ref ref, size_t size)
{
    if (ref == BATTLE_VM) {
        assert(size == 4);
        return &battle_vm;
    }
    if (ref == STRIP_MODE) {
        assert(size == 1);
        return &mode;
    }
    if (ref == STRIP_FLAGS) {
        assert(size == 4);
        return &flags;
    }
    assert(ref >= 100 && ref < 100 + ref_count);
    return (void *)refs[ref - 100];
}

int32_t khdays_impl_ScriptBuiltin_ScrollUnitStripFromPadMasks(khdays_ref vm, uint32_t id)
{
    assert(vm == VM && (id == BUILTIN || id == BUILTIN + 1));
    ++calls;
    return 2;
}

int32_t (*khdays_route_ScriptBuiltin_ScrollUnitStripFromPadMasks)(khdays_ref, uint32_t) =
    khdays_impl_ScriptBuiltin_ScrollUnitStripFromPadMasks;

void ScriptVm_ReadArguments(khdays_ref arguments)
{
    const khdays_ref *block = window_host(arguments, 16);
    assert(block[0] == VM && block[1] == SCROLL_MASK_FORMAT);
    *(uint32_t *)window_host(block[2], 4) = pressed;
    *(uint32_t *)window_host(block[3], 4) = repeated;
    ++argument_reads;
}

uint32_t Scene_GetCurrentId(void) { return scene; }
uint32_t Scene_GetSubmode(void) { return submode; }
khdays_ref Battle_GetContext(void) { return battle; }
int MenuGraphics_IsSubDisplayStateSeven(void) { return subdisplay; }
int MenuGraphics_GetUnitStripState(void) { return strip_state; }
uint32_t Pad_GetHeld(void) { return held; }
uint32_t Touch_GetFlags(void) { return touch; }
int32_t MenuGraphics_GetSelectedUnit(void) { return current; }

uint32_t MenuGraphics_FindNextUnmarkedUnitStripUnit(void)
{
    assert(calls == 1 && argument_reads == 1 && scene == 2 && submode == 0 && mode == 1);
    ++searches;
    return candidate;
}

int32_t MenuGraphics_RequestUnitSelection(int32_t unit)
{
    assert(calls == 1 && searches == 1 && (uint32_t)unit == candidate);
    ++requests;
    requested = unit;
    return 1;
}

static void check_input(uint32_t id, uint32_t expected_unit)
{
    calls = argument_reads = searches = requests = 0;
    requested = ref_count = 0;
    assert(khdays_route_ScriptBuiltin_ScrollUnitStripFromPadMasks(VM, id) == 2);
    assert(calls == 1 && requested == expected_unit && requests == !!expected_unit);
}

int main(void)
{
    check_input(BUILTIN, 0);
    gameplay_install_cycle_unplaced_deployment_units();
    check_input(BUILTIN, UNPLACED);
    candidate = FIRST_UNPLACED;
    current = UNPLACED;
    check_input(BUILTIN, FIRST_UNPLACED);
    candidate = 0;
    check_input(BUILTIN, 0);
    assert(searches == 1);
    candidate = current;
    check_input(BUILTIN, 0);
    assert(searches == 1);
    candidate = UNPLACED;
    current = CURRENT;

    pressed = SELECT | 1;
    check_input(BUILTIN, 0);
    pressed = R;
    check_input(BUILTIN, 0);
    pressed = 0;
    check_input(BUILTIN, 0);
    pressed = SELECT;
    touch = 2;
    check_input(BUILTIN, 0);
    touch = 0;
    held = SELECT | 2;
    check_input(BUILTIN, 0);
    held = SELECT;
    repeated = R;
    check_input(BUILTIN, 0);
    repeated = L;
    check_input(BUILTIN, 0);
    repeated = 0;

    check_input(BUILTIN + 1, 0);
    scene = 4;
    check_input(BUILTIN, 0);
    scene = 2;
    submode = 1;
    check_input(BUILTIN, 0);
    submode = 0;
    subdisplay = 0;
    check_input(BUILTIN, 0);
    subdisplay = 1;
    strip_state = 3;
    check_input(BUILTIN, 0);
    strip_state = 1;
    mode = 2;
    check_input(BUILTIN, 0);
    mode = 1;
    flags = 0;
    check_input(BUILTIN, 0);
    flags = 0x10;
    battle_vm = 0;
    check_input(BUILTIN, 0);
    battle_vm = VM;
    battle = 0;
    check_input(BUILTIN, 0);
    puts("Cycle unplaced deployment units: OK");
    return 0;
}
