#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "gameplay_qol.h"
#include "window.h"

enum { TABLE = 0x100, ENTRY_SIZE = 100, ENTRY_COUNT = 512 };
static uint8_t entries[ENTRY_COUNT][ENTRY_SIZE];
static int loaded, complete_table, poll_result;

void *window_host(khdays_ref address, size_t size)
{
    assert(address == TABLE && size == sizeof(entries));
    return entries;
}

khdays_ref SystemData_GetTable(uint32_t id)
{
    assert(id == 11);
    return loaded ? TABLE : 0;
}

int khdays_impl_SystemData_PollLoads(void)
{
    if (complete_table)
        loaded = 1;
    return poll_result;
}

int (*khdays_route_SystemData_PollLoads)(void) = khdays_impl_SystemData_PollLoads;

static void set_entry(unsigned index, uint8_t type, uint8_t offer, uint8_t deadline, uint8_t retry)
{
    entries[index][0] = type;
    entries[index][0x0d] = offer;
    entries[index][0x10] = deadline;
    entries[index][0x11] = retry;
    entries[index][0x12] = 60;
}

int main(int argc, char **argv)
{
    assert(argc == 2);
    int deadlines = !strcmp(argv[1], "deadlines") || !strcmp(argv[1], "both");
    int retries = !strcmp(argv[1], "retries") || !strcmp(argv[1], "both");
    assert(deadlines || retries || !strcmp(argv[1], "stock"));

    set_entry(298, 2, 8, 4, 0xff); /* Calendar-based repost. */
    set_entry(58, 2, 60, 20, 10);  /* Fixed retry and success cooldowns. */
    set_entry(281, 2, 40, 5, 20);  /* Group representative. */
    set_entry(196, 5, 40, 8, 20);  /* Alternate group member. */
    set_entry(357, 2, 40, 234, 91);
    set_entry(36, 2, 0, 0, 35);    /* Offer without a time limit. */
    set_entry(0, 2, 1, 1, 1);
    set_entry(1, 2, 1, 0, 0);
    set_entry(2, 2, 1, 0, 0xfd);
    set_entry(3, 2, 1, 0, 0xfe);
    set_entry(10, 3, 40, 6, 90);  /* Automatic start. */
    set_entry(11, 4, 40, 7, 90);  /* Other entry type. */
    set_entry(511, 2, 40, 252, 3);

    complete_table = 1;
    poll_result = 1;
    assert(khdays_route_SystemData_PollLoads() == 1 && entries[298][0x10] == 4);
    if (deadlines)
        gameplay_install_longer_quest_deadlines();
    if (retries)
        gameplay_install_shorter_quest_retries();
    assert(khdays_route_SystemData_PollLoads() == 1 && entries[298][0x10] == 4 && entries[58][0x11] == 10);

    loaded = 0;
    complete_table = 0;
    poll_result = 0;
    assert(khdays_route_SystemData_PollLoads() == 0 && entries[298][0x10] == 4 && entries[58][0x11] == 10);
    complete_table = 1;
    /* The quest table can complete while a later table still has a pending request. */
    assert(khdays_route_SystemData_PollLoads() == 0);
    assert(entries[298][0x10] == (deadlines ? 9 : 4) && entries[58][0x11] == (retries ? 5 : 10));
    poll_result = 1;
    assert(khdays_route_SystemData_PollLoads() == 1);
    assert(entries[298][0x10] == (deadlines ? 9 : 4) && entries[58][0x11] == (retries ? 5 : 10));
    assert(entries[281][0x10] == (deadlines ? 10 : 5) && entries[281][0x11] == (retries ? 10 : 20));
    assert(entries[357][0x10] == (deadlines ? 239 : 234) && entries[357][0x11] == (retries ? 81 : 91));
    assert(entries[511][0x10] == (deadlines ? 255 : 252) && entries[511][0x11] == (retries ? 2 : 3));
    assert(entries[10][0x10] == 6 && entries[11][0x10] == 7 && entries[196][0x10] == 8);
    assert(entries[10][0x11] == 90 && entries[11][0x11] == 90 && entries[196][0x11] == 20);
    assert(entries[0][0x11] == 1 && entries[1][0x10] == 0 && entries[1][0x11] == 0);
    assert(entries[2][0x11] == 0xfd && entries[3][0x11] == 0xfe && entries[298][0x11] == 0xff);
    assert(entries[36][0x11] == 35 && entries[58][0x0d] == 60 && entries[58][0x12] == 60);

    loaded = 0;
    memset(entries, 0, sizeof(entries));
    set_entry(58, 2, 60, 20, 10);
    assert(khdays_route_SystemData_PollLoads() == 1);
    assert(entries[58][0x10] == (deadlines ? 25 : 20) && entries[58][0x11] == (retries ? 5 : 10));
    printf("quest table (%s): OK\n", argv[1]);
    return 0;
}
