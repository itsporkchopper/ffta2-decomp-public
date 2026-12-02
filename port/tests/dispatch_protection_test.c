#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "gameplay_qol.h"
#include "window.h"

enum { CONTEXT = 0x10, ENTRY = 0x120, UNIT = 0xc00, MENU = 0x200 };
_Alignas(uint32_t) static uint8_t memory[0xe00];
static int mode, assignment_active, quest_id, window_exists = 1, full_record = 1;
static unsigned stock_calls, disabled_rows;

void *window_host(khdays_ref address, size_t size)
{
    assert(address + size <= sizeof(memory));
    return memory + address;
}

uint32_t Unit_GetProperty(khdays_ref unit, int property)
{
    assert(unit == UNIT);
    if (property == 8)
        return assignment_active ? 0x0200 : 0;
    if (property == 0x26)
        return full_record ? UNIT + 0x4e : 0;
    assert(property == 0x12);
    return quest_id;
}

unsigned int PartyMenu_GetEntryMode(void)
{
    return mode;
}

khdays_ref Obj_FindById(int id)
{
    assert(id == 17);
    return window_exists ? MENU : 0;
}

void Obj_SetChoiceDisabled(khdays_ref menu, uint32_t row, int disabled)
{
    assert(menu == MENU && row < 5 && disabled == 1);
    disabled_rows |= 1u << row;
}

void khdays_impl_PartyMenu_UpdateChoiceAvailability(khdays_ref context)
{
    assert(context == CONTEXT);
    stock_calls++;
    disabled_rows = 1u << 1; /* An unrelated stock restriction. */
}

void (*khdays_route_PartyMenu_UpdateChoiceAvailability)(khdays_ref) =
    khdays_impl_PartyMenu_UpdateChoiceAvailability;

static void set_word(khdays_ref address, uint32_t word)
{
    memcpy(window_host(address, 4), &word, 4);
}

int main(void)
{
    set_word(CONTEXT + 0x6c, ENTRY);
    set_word(CONTEXT + 0xcc, 17);
    set_word(ENTRY, UNIT);
    set_word(MENU + 0x0c, 2);
    memory[MENU + 0x68c] = 5;
    memory[MENU + 0x69c + 4 * 2] = 8;
    assignment_active = 1;
    quest_id = 10;

    khdays_route_PartyMenu_UpdateChoiceAvailability(CONTEXT);
    assert(disabled_rows == 2);
    gameplay_install_protect_dispatched_units();
    khdays_route_PartyMenu_UpdateChoiceAvailability(CONTEXT);
    assert(disabled_rows == (2 | 1 << 4));

    mode = 2;
    memory[MENU + 0x69c] = 12;
    khdays_route_PartyMenu_UpdateChoiceAvailability(CONTEXT);
    assert(disabled_rows == 3);
    memory[MENU + 0x69c] = 7;
    khdays_route_PartyMenu_UpdateChoiceAvailability(CONTEXT);
    assert(disabled_rows == 2); /* The requested action is absent. */
    memory[MENU + 0x69c] = 12;

    mode = 4;
    khdays_route_PartyMenu_UpdateChoiceAvailability(CONTEXT);
    assert(disabled_rows == 2);
    mode = 2;
    quest_id = 0;
    khdays_route_PartyMenu_UpdateChoiceAvailability(CONTEXT);
    assert(disabled_rows == 2);
    assignment_active = 0;
    quest_id = 10;
    khdays_route_PartyMenu_UpdateChoiceAvailability(CONTEXT);
    assert(disabled_rows == 2);
    assignment_active = 1;
    window_exists = 0;
    khdays_route_PartyMenu_UpdateChoiceAvailability(CONTEXT);
    assert(disabled_rows == 2 && stock_calls == 8);
    puts("dispatch protection: OK");

    window_exists = 1;
    mode = 0;
    assignment_active = 0;
    memory[UNIT + 0x68] = 7;
    khdays_route_PartyMenu_UpdateChoiceAvailability(CONTEXT);
    assert(disabled_rows == 2);
    gameplay_install_protect_training_units();
    khdays_route_PartyMenu_UpdateChoiceAvailability(CONTEXT);
    assert(disabled_rows == (2 | 1 << 4));

    memory[UNIT + 0x68] = 0xb2;
    khdays_route_PartyMenu_UpdateChoiceAvailability(CONTEXT);
    assert(disabled_rows == 2);
    memory[UNIT + 0x68] = 0;
    khdays_route_PartyMenu_UpdateChoiceAvailability(CONTEXT);
    assert(disabled_rows == 2);

    memory[UNIT + 0x68] = 7;
    full_record = 0;
    khdays_route_PartyMenu_UpdateChoiceAvailability(CONTEXT);
    assert(disabled_rows == 2);
    full_record = 1;
    mode = 2;
    khdays_route_PartyMenu_UpdateChoiceAvailability(CONTEXT);
    assert(disabled_rows == 2);
    memory[UNIT + 0x68] = 0;
    assignment_active = 1;
    khdays_route_PartyMenu_UpdateChoiceAvailability(CONTEXT);
    assert(disabled_rows == 3);
    puts("protect training units: OK");
    return 0;
}
