#include <assert.h>
#include <stdint.h>
#include <stdio.h>

#include "gameplay_qol.h"
#include "window.h"

enum { DEFINITION = 0x100, REGULAR_QUEST = 2, ALTERNATE_ENTRY = 5 };
static uint8_t definition[0x2b];
static uint32_t stock_days;
static int stock_calls, has_definition = 1;

void *window_host(khdays_ref address, size_t size)
{
    assert(address == DEFINITION && size == sizeof(definition));
    return definition;
}

khdays_ref SystemData_GetMenuEntryDefinition(int32_t entry)
{
    assert(entry == 124 && stock_calls == 1);
    return has_definition ? DEFINITION : 0;
}

uint32_t khdays_impl_MenuWidget_GetEntryInitialDayCountdown(uint32_t entry)
{
    assert(entry == 124);
    ++stock_calls;
    return stock_days;
}

uint32_t (*khdays_route_MenuWidget_GetEntryInitialDayCountdown)(uint32_t) =
    khdays_impl_MenuWidget_GetEntryInitialDayCountdown;

static void expect_days(uint32_t expected)
{
    stock_calls = 0;
    assert(khdays_route_MenuWidget_GetEntryInitialDayCountdown(124) == expected);
    assert(stock_calls == 1);
}

int main(void)
{
    definition[0] = REGULAR_QUEST;
    definition[0x2a] = 1;
    stock_days = 5;
    expect_days(5);

    gameplay_install_shorter_dispatches();
    expect_days(3);
    stock_days = 4;
    expect_days(2);
    stock_days = 1;
    expect_days(1);
    stock_days = 0;
    expect_days(0);

    stock_days = 11;
    definition[0x2a] = 0;
    expect_days(11);
    definition[0x2a] = 1;
    definition[0] = ALTERNATE_ENTRY;
    expect_days(11);

    definition[0] = REGULAR_QUEST;
    has_definition = 0;
    expect_days(11);
    puts("dispatch duration: OK");
    return 0;
}
