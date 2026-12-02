#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "gameplay_qol.h"
#include "window.h"

enum { BANNER = 0x100, COMMANDS = 0x200, COMMAND_COUNT = 11 };
typedef struct {
    uint8_t opcode, padding[3];
    uint32_t operand;
} Command;

static Command original[COMMAND_COUNT], commands[COMMAND_COUNT];
static khdays_ref command_buffer;
static uint8_t count;
static int stock_calls;
static uint8_t build_count = COMMAND_COUNT;
static khdays_ref build_buffer = COMMANDS;

void *window_host(khdays_ref address, size_t size)
{
    if (address == BANNER + 0x9c && size == sizeof(command_buffer))
        return &command_buffer;
    if (address == BANNER + 0xa0 && size == sizeof(count))
        return &count;
    assert(address == COMMANDS + 6 * sizeof(Command) && size == sizeof(Command));
    return &commands[6];
}

void khdays_impl_UiWindow_BuildBattleStartBannerSequence(khdays_ref banner)
{
    assert(banner == BANNER);
    memcpy(commands, original, sizeof(commands));
    count = build_count;
    command_buffer = build_buffer;
    ++stock_calls;
}

void (*khdays_route_UiWindow_BuildBattleStartBannerSequence)(khdays_ref) =
    khdays_impl_UiWindow_BuildBattleStartBannerSequence;

static void build(void)
{
    stock_calls = 0;
    khdays_route_UiWindow_BuildBattleStartBannerSequence(BANNER);
    assert(stock_calls == 1 && count == build_count);
}

int main(void)
{
    memset(original, 0xfe, sizeof(original));
    original[5].opcode = 5;
    original[5].operand = 30;
    original[6].opcode = 6;
    original[6].operand = 3;

    build();
    assert(!memcmp(commands, original, sizeof(commands)));

    gameplay_install_auto_advance_battle_banner();
    build();
    Command expected[COMMAND_COUNT];
    memcpy(expected, original, sizeof(expected));
    expected[6].opcode = 7;
    expected[6].operand = (45u << 16) | 3;
    assert(!memcmp(commands, expected, sizeof(commands)));

    original[6].operand = 1;
    build();
    assert(!memcmp(commands, original, sizeof(commands)));
    original[6].operand = 3;
    build_count = 6;
    build();
    assert(!memcmp(commands, original, sizeof(commands)));
    build_count = COMMAND_COUNT;
    build_buffer = 0;
    build();
    assert(!memcmp(commands, original, sizeof(commands)));

    puts("battle banner: OK");
    return 0;
}
