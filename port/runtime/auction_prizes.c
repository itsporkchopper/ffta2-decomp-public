#include "gameplay_qol.h"

#include <stdint.h>

#include "window.h"

extern void (*khdays_route_WorldMap_RollAuctionRewards)(khdays_ref, uint32_t);
extern void khdays_impl_WorldMap_RollAuctionRewards(khdays_ref group_data, uint32_t group);
extern uint32_t Auction_GetAssignmentGroupFlagMaskOne(int group);
extern khdays_ref Auction_GetSavedState(void);
extern khdays_ref Auction_GetAreaRewardData(int area);
extern khdays_ref Auction_GetRewardData(int group);
extern int Inventory_GetOwnedCount(uint32_t item);
extern int SaveData_GetFlag(uint32_t flag);

enum {
    GROUP_COUNT = 8, PRIZE_AREA_COUNT = 20, AREAS_PER_GROUP = 4, GROUP_AREAS_OFFSET = 8,
    AREA_PRIZES_OFFSET = 0x2c, GROUP_PRIZES_OFFSET = 0x5c, PRIZES_PER_TABLE = 8,
    LAST_EQUIPMENT = 0x19b,
};

typedef struct {
    uint16_t item, required_flag;
} AuctionPrize;

_Static_assert(sizeof(AuctionPrize) == 4, "DS auction prize layout");

static int is_equipment(uint16_t item)
{
    return item > 0 && item <= LAST_EQUIPMENT;
}

static void prefer_unowned_equipment(khdays_ref selected_item, khdays_ref table)
{
    uint16_t *selected = window_host(selected_item, sizeof(*selected));
    if (!table || !is_equipment(*selected) || !Inventory_GetOwnedCount(*selected))
        return;

    const AuctionPrize *prizes = window_host(table, PRIZES_PER_TABLE * sizeof(*prizes));
    unsigned rolled = 0;
    while (rolled < PRIZES_PER_TABLE && prizes[rolled].item != *selected)
        ++rolled;
    if (rolled == PRIZES_PER_TABLE)
        return;

    /* Keep the stock draw and walk forward in the same prize pool. */
    for (unsigned next = 1; next < PRIZES_PER_TABLE; ++next) {
        const AuctionPrize *prize = &prizes[(rolled + next) % PRIZES_PER_TABLE];
        if (is_equipment(prize->item) && (!prize->required_flag || SaveData_GetFlag(prize->required_flag)) &&
            !Inventory_GetOwnedCount(prize->item)) {
            *selected = prize->item;
            return;
        }
    }
}

static void roll_with_unowned_prizes(khdays_ref group_data, uint32_t group)
{
    khdays_impl_WorldMap_RollAuctionRewards(group_data, group);
    if (group >= GROUP_COUNT || !Auction_GetAssignmentGroupFlagMaskOne(group))
        return;

    khdays_ref saved = Auction_GetSavedState();
    const uint8_t *areas = window_host(group_data + GROUP_AREAS_OFFSET, AREAS_PER_GROUP);
    for (unsigned i = 0; i < AREAS_PER_GROUP; ++i) {
        unsigned area = areas[i];
        if (area > 0 && area <= PRIZE_AREA_COUNT)
            prefer_unowned_equipment(saved + AREA_PRIZES_OFFSET + area * sizeof(uint16_t),
                                     Auction_GetAreaRewardData(area));
    }
    prefer_unowned_equipment(saved + GROUP_PRIZES_OFFSET + group * sizeof(uint16_t),
                             Auction_GetRewardData(group));
}

void gameplay_install_prioritize_unowned_auction_prizes(void)
{
    khdays_route_WorldMap_RollAuctionRewards = roll_with_unowned_prizes;
}
