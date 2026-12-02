#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "gameplay_qol.h"
#include "window.h"

enum {
    PARTY_POINTER = 0x02143ca0, CONTEXT = 0x100, ENTRY_A = 0x800, ENTRY_B = 0x870,
    ENTRIES = CONTEXT + 8, SELECTED = CONTEXT + 0x6c, INITIAL = CONTEXT + 0x70,
    ENTRY_COUNT = CONTEXT + 0x608, SELECTED_INDEX = CONTEXT + 0x609,
    UNIT_A = 0x1000, UNIT_B = 0x1200, PREVIOUS_SCENE = 0x1800,
};

static union { uint32_t word[0x2000 / 4]; uint8_t byte[0x2000]; } memory;
static khdays_ref party = CONTEXT;
static uint16_t current_scene = 3;
static uint32_t mode, selected_unit;
static uint32_t template_b = 7, race_b = 1, name_b = 541, job_b = 3, assigned_number_b = 2;
static uint8_t cursor_x, cursor_y;
static int reordered, missing, freed, map_resets, last_scene;

void *window_host(khdays_ref ref, size_t size)
{
    if (ref == PARTY_POINTER) {
        assert(size == 4);
        return &party;
    }
    assert(ref + size <= sizeof(memory));
    return memory.byte + ref;
}

static uint32_t *word(khdays_ref ref) { return window_host(ref, 4); }
static uint8_t *byte(khdays_ref ref) { return window_host(ref, 1); }
uint32_t Scene_GetCurrentId(void) { return current_scene; }
khdays_ref Scene_GetPreviousState(void) { return PREVIOUS_SCENE; }
uint32_t PartyMenu_GetEntryMode(void) { return mode; }
void MapCursor_SetTilePosition(uint32_t x, uint32_t y) { cursor_x = x; cursor_y = y; }

uint32_t Unit_EncodeStorageReference(khdays_ref unit)
{
    if (unit == UNIT_A)
        return 0x10000;
    assert(unit == UNIT_B);
    return job_b ? 0x20000 : 0;
}

uint32_t Unit_GetProperty(khdays_ref unit, int property)
{
    if (unit == UNIT_A)
        return unit + property;
    assert(unit == UNIT_B);
    switch (property) {
    case 4: return template_b;
    case 5: return race_b;
    case 6: return job_b;
    case 7: return assigned_number_b;
    case 9: return name_b;
    default: assert(0); return 0;
    }
}

void PartyMenu_SelectUnitEntry(khdays_ref ctx, khdays_ref entry)
{
    assert(ctx == CONTEXT);
    *word(SELECTED) = entry;
    *byte(SELECTED_INDEX) = entry == *word(ENTRIES) ? 0 : 1;
    selected_unit = *word(entry);
}

void khdays_impl_PartyMenu_ImportUnitListState(khdays_ref ctx)
{
    assert(ctx == CONTEXT);
    memset(memory.byte + CONTEXT, 0, 0x624);
    *word(ENTRIES) = reordered ? ENTRY_B : ENTRY_A;
    *word(ENTRIES + 4) = reordered ? ENTRY_A : ENTRY_B;
    *byte(ENTRY_COUNT) = missing ? 1 : 2;
    *word(ENTRY_A) = UNIT_A;
    *word(ENTRY_B) = UNIT_B;
    *byte(ENTRY_A + 0x6e) = reordered ? 6 : 2;
    *byte(ENTRY_A + 0x6f) = reordered ? 4 : 3;
    *byte(ENTRY_B + 0x6e) = reordered ? 7 : 3;
    *byte(ENTRY_B + 0x6f) = reordered ? 4 : 3;
    *word(INITIAL) = *word(SELECTED) = *word(ENTRIES);
    selected_unit = *word(*word(INITIAL));
    MapCursor_SetTilePosition(*byte(*word(INITIAL) + 0x6e), *byte(*word(INITIAL) + 0x6f));
}

void khdays_impl_PartyMenu_FreeContext(void)
{
    ++freed;
    party = 0;
    *word(SELECTED) = 0;
}

void khdays_impl_WorldMap_ResetMenuResumeStates(void) { ++map_resets; }
void khdays_impl_Scene_RequestChange(uint32_t scene) { last_scene = scene; }

void (*khdays_route_PartyMenu_ImportUnitListState)(khdays_ref) = khdays_impl_PartyMenu_ImportUnitListState;
void (*khdays_route_PartyMenu_FreeContext)(void) = khdays_impl_PartyMenu_FreeContext;
void (*khdays_route_WorldMap_ResetMenuResumeStates)(void) = khdays_impl_WorldMap_ResetMenuResumeStates;
void (*khdays_route_Scene_RequestChange)(uint32_t) = khdays_impl_Scene_RequestChange;

static void open_party(void)
{
    party = CONTEXT;
    khdays_route_PartyMenu_ImportUnitListState(CONTEXT);
}

static void close_with_member_b(void)
{
    PartyMenu_SelectUnitEntry(CONTEXT, ENTRY_B);
    khdays_route_PartyMenu_FreeContext();
}

static void expect_selection(khdays_ref entry, uint8_t index, uint8_t x, uint8_t y)
{
    assert(*word(SELECTED) == entry && *word(INITIAL) == entry);
    assert(*byte(SELECTED_INDEX) == index && selected_unit == *word(entry));
    assert(cursor_x == x && cursor_y == y);
}

int main(void)
{
    *(uint16_t *)window_host(PREVIOUS_SCENE, 2) = 4;

    open_party();
    close_with_member_b();
    open_party();
    expect_selection(ENTRY_A, 0, 2, 3);
    gameplay_install_remember_party_unit();

    close_with_member_b();
    khdays_route_PartyMenu_FreeContext();
    open_party();
    expect_selection(ENTRY_B, 1, 3, 3);
    reordered = 1;
    assigned_number_b = 1;
    job_b = 4;
    open_party();
    expect_selection(ENTRY_B, 0, 7, 4);

    reordered = 0;
    mode = 3;
    open_party();
    expect_selection(ENTRY_A, 0, 2, 3);
    khdays_route_PartyMenu_FreeContext();

    mode = 0;
    *(uint16_t *)window_host(PREVIOUS_SCENE, 2) = 2;
    open_party();
    expect_selection(ENTRY_A, 0, 2, 3);
    khdays_route_PartyMenu_FreeContext();
    *(uint16_t *)window_host(PREVIOUS_SCENE, 2) = 4;

    missing = 1;
    open_party();
    expect_selection(ENTRY_A, 0, 2, 3);
    missing = 0;
    ++name_b;
    open_party();
    expect_selection(ENTRY_A, 0, 2, 3);
    --name_b;
    open_party();
    expect_selection(ENTRY_B, 1, 3, 3);

    khdays_route_Scene_RequestChange(4);
    assert(last_scene == 4);
    open_party();
    expect_selection(ENTRY_B, 1, 3, 3);
    khdays_route_WorldMap_ResetMenuResumeStates();
    assert(map_resets == 1);
    open_party();
    expect_selection(ENTRY_A, 0, 2, 3);
    close_with_member_b();
    khdays_route_Scene_RequestChange(9);
    assert(last_scene == 9);
    open_party();
    expect_selection(ENTRY_A, 0, 2, 3);
    assert(freed == 6);
    puts("Remember Party unit: OK");
    return 0;
}
