#include <assert.h>
#include <stdint.h>
#include <stdio.h>

#include "gameplay_qol.h"
#include "window.h"

enum {
    GROUP = 1, GROUP_DATA = 0x100, SAVED = 0x300,
    AREA_ROWS = 0x400, GROUP_ROW = 0x500,
};
typedef struct {
    uint16_t item, required_flag;
} RewardEntry;

static const uint8_t areas[4] = {2, 1, 3, 0};
static uint16_t lots[24], groups[8];
static uint16_t rolled_group_item = 0x11e;
static const RewardEntry area_rows[3][8] = {
    [1] = {{0x183, 0}, {0x14, 7}, {0x08, 0}, {0x4c, 0}},
    [2] = {{0x94, 0}, {0x95, 0}},
};
static const RewardEntry group_row[8] = {
    {0x11e, 0}, {0x141, 0}, {0x162, 0}, {0xb2, 0}, {0x10f, 0}, {0x105, 0}, {0x163, 0}, {0x138, 0},
};
static int stock_calls, unlock, owns_all;
static int prizes_enabled = 1;

void *window_host(khdays_ref address, size_t size)
{
    if (address == GROUP_DATA + 8 && size == sizeof(areas))
        return (void *)areas;
    if (address >= SAVED + 0x2c && address < SAVED + 0x5c && size == sizeof(uint16_t))
        return &lots[(address - SAVED - 0x2c) / 2];
    if (address == SAVED + 0x5c + 2 * GROUP && size == sizeof(uint16_t))
        return &groups[GROUP];
    if (address == GROUP_ROW && size == sizeof(group_row))
        return (void *)group_row;
    assert(address >= AREA_ROWS && address < GROUP_ROW && size == sizeof(area_rows[0]));
    return (void *)area_rows[(address - AREA_ROWS) / sizeof(area_rows[0])];
}

void khdays_impl_WorldMap_RollAuctionRewards(khdays_ref group_data, uint32_t group)
{
    assert(group_data == GROUP_DATA && group == GROUP);
    ++stock_calls;
    if (prizes_enabled) {
        lots[2] = 0x183;
        lots[1] = 0x1ae;
        lots[3] = 0x94;
        groups[GROUP] = rolled_group_item;
    }
}

void (*khdays_route_WorldMap_RollAuctionRewards)(khdays_ref, uint32_t) =
    khdays_impl_WorldMap_RollAuctionRewards;

uint32_t Auction_GetAssignmentGroupFlagMaskOne(int group)
{
    assert(group == GROUP);
    return prizes_enabled;
}

khdays_ref Auction_GetSavedState(void)
{
    assert(prizes_enabled);
    return SAVED;
}

khdays_ref Auction_GetAreaRewardData(int area)
{
    assert(area > 0 && area <= 3);
    return AREA_ROWS + (area - 1) * sizeof(area_rows[0]);
}

khdays_ref Auction_GetRewardData(int group)
{
    assert(group == GROUP);
    return GROUP_ROW;
}

int Inventory_GetOwnedCount(uint32_t item)
{
    assert(item > 0 && item <= 0x19b);
    return owns_all || item == 0x183 || item == 0x11e || item == 0x138;
}

int SaveData_GetFlag(uint32_t flag)
{
    assert(flag == 7);
    return unlock;
}

static void roll(void)
{
    stock_calls = 0;
    khdays_route_WorldMap_RollAuctionRewards(GROUP_DATA, GROUP);
    assert(stock_calls == 1 && lots[1] == 0x1ae && lots[3] == 0x94 && lots[20] == 0x99);
}

int main(void)
{
    lots[20] = 0x99;
    roll();
    assert(lots[2] == 0x183 && groups[GROUP] == 0x11e);

    gameplay_install_prioritize_unowned_auction_prizes();
    roll();
    assert(lots[2] == 0x08 && groups[GROUP] == 0x141);

    unlock = 1;
    rolled_group_item = 0x138;
    roll();
    assert(lots[2] == 0x14 && groups[GROUP] == 0x141);

    owns_all = 1;
    roll();
    assert(lots[2] == 0x183 && groups[GROUP] == 0x138);

    prizes_enabled = 0;
    owns_all = 0;
    roll();
    assert(lots[2] == 0x183 && groups[GROUP] == 0x138);
    puts("auction prizes: OK");
    return 0;
}
