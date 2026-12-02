#include <assert.h>
#include <stdint.h>
#include <stdio.h>

#include "gameplay_qol.h"
#include "window.h"

enum { SAVED = 0x100, DEFINITION = 0x200, ENTRY = 60 };
static uint8_t saved[2];
static uint8_t type = 2, stock_countdown = 40;
static int stock_calls;

void *window_host(khdays_ref address, size_t size)
{
    if (address == SAVED && size == sizeof(saved))
        return saved;
    assert(address == DEFINITION && size == sizeof(type));
    return &type;
}

khdays_ref MenuWidget_GetSavedEntryRecord(uint32_t entry)
{
    assert(entry == ENTRY);
    return SAVED;
}

khdays_ref SystemData_GetMenuEntryDefinition(int32_t entry)
{
    assert(entry == ENTRY && stock_calls == 1);
    return DEFINITION;
}

void khdays_impl_MenuWidget_StartEntryCountdown(uint32_t entry)
{
    assert(entry == ENTRY);
    ++stock_calls;
    if ((saved[0] & 15) == 1) {
        saved[0] = 0x12;
        saved[1] = stock_countdown;
    }
}

void (*khdays_route_MenuWidget_StartEntryCountdown)(uint32_t) = khdays_impl_MenuWidget_StartEntryCountdown;

static void list_entry(uint8_t state, uint8_t saved_days, uint8_t expected_state, uint8_t expected_days)
{
    saved[0] = state;
    saved[1] = saved_days;
    stock_calls = 0;
    khdays_route_MenuWidget_StartEntryCountdown(ENTRY);
    assert(stock_calls == 1 && saved[0] == expected_state && saved[1] == expected_days);
}

int main(void)
{
    list_entry(1, 0, 0x12, 40);
    gameplay_install_longer_quest_offers();
    list_entry(1, 0, 0x12, 45);
    list_entry(0x12, 35, 0x12, 35);
    list_entry(0x13, 8, 0x13, 8);

    type = 5;
    list_entry(1, 0, 0x12, 40);
    type = 2;
    stock_countdown = 0;
    list_entry(1, 0, 0x12, 0);
    stock_countdown = 253;
    list_entry(1, 0, 0x12, 255);
    puts("quest offers: OK");
    return 0;
}
