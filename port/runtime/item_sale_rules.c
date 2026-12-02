#include "gameplay_qol.h"
#include "rare_consumables.h"

#include <stdint.h>

#include "window.h"

extern int (*khdays_route_ItemMenu_CanSellItem)(uint32_t item);
extern int khdays_impl_ItemMenu_CanSellItem(uint32_t item);
extern khdays_ref ItemData_GetRecord(int32_t item);
extern khdays_ref SystemData_GetTable(uint32_t table);
extern int Inventory_GetOwnedCount(uint32_t item);
extern int ItemMenu_GetItemListingFlag(uint32_t item);
extern int SaveData_GetFlag(uint32_t flag);
extern uint32_t EventScript_GetSavedEventState(void);
extern uint32_t Pad_GetHeld(void);

enum {
    EQUIPMENT_END = 0x19c, ITEM_FLAGS_OFFSET = 0x24, LIMITED_STOCK = 0x20,
    FIRST_LOOT = 0x1af, LAST_LOOT = 0x27a, SELECT_BUTTON = 4,
    BAZAAR_GROUP_TABLE = 25, BAZAAR_RECIPE_TABLE = 26, BAZAAR_GROUP_COUNT = 106,
    OUTPUTS_PER_GROUP = 10, INGREDIENTS_PER_RECIPE = 3,
    PROTECT_LIMITED_STOCK = 1, PROTECT_READY_BAZAAR_LOOT = 2, PROTECT_RARE_CONSUMABLE_SALES = 4,
    PROTECT_UNLISTED_EQUIPMENT_SALES = 8,
};

typedef struct {
    uint16_t item;
    uint8_t indicator_group, unused;
} BazaarOutput;

typedef struct {
    uint16_t min_event_state, required_flag;
    BazaarOutput outputs[OUTPUTS_PER_GROUP];
} BazaarGroup;

typedef struct {
    uint16_t ingredients[INGREDIENTS_PER_RECIPE], unused;
} ItemRecipeRow;

_Static_assert(sizeof(BazaarGroup) == 44 && offsetof(BazaarGroup, outputs) == 4 &&
               sizeof(ItemRecipeRow) == 8, "DS Bazaar table layout");

static unsigned sale_rules;

static int is_limited_stock(uint32_t item)
{
    khdays_ref record = ItemData_GetRecord(item);
    if (!record)
        return 0;
    const uint8_t *flags = window_host(record + ITEM_FLAGS_OFFSET, sizeof(*flags));
    return (*flags & LIMITED_STOCK) != 0;
}

static int have_recipe_ingredients(const ItemRecipeRow *recipe)
{
    for (unsigned i = 0; i < INGREDIENTS_PER_RECIPE; ++i) {
        uint16_t ingredient = recipe->ingredients[i];
        if (ingredient && Inventory_GetOwnedCount(ingredient) <= 0)
            return 0;
    }
    return 1;
}

static int loot_is_needed_by_ready_recipe(uint32_t item)
{
    khdays_ref group_table = SystemData_GetTable(BAZAAR_GROUP_TABLE);
    khdays_ref recipe_table = SystemData_GetTable(BAZAAR_RECIPE_TABLE);
    if (!group_table || !recipe_table)
        return 0;

    const BazaarGroup *groups = window_host(group_table, BAZAAR_GROUP_COUNT * sizeof(*groups));
    const ItemRecipeRow *recipes = window_host(recipe_table, EQUIPMENT_END * sizeof(*recipes));
    uint32_t story = EventScript_GetSavedEventState();
    for (unsigned i = 0; i < BAZAAR_GROUP_COUNT; ++i) {
        const BazaarGroup *group = &groups[i];
        if (group->min_event_state > story ||
            (group->required_flag && !SaveData_GetFlag(group->required_flag)))
            continue;

        for (unsigned j = 0; j < OUTPUTS_PER_GROUP; ++j) {
            uint16_t output = group->outputs[j].item;
            if (!output || output >= EQUIPMENT_END)
                continue;
            const ItemRecipeRow *recipe = &recipes[output];
            const uint16_t *ingredients = recipe->ingredients;
            if ((ingredients[0] == item || ingredients[1] == item || ingredients[2] == item) &&
                !ItemMenu_GetItemListingFlag(output) && have_recipe_ingredients(recipe))
                return 1;
        }
    }
    return 0;
}

static int can_sell_with_protection(uint32_t item)
{
    int can_sell = khdays_impl_ItemMenu_CanSellItem(item);
    if (!can_sell)
        return can_sell;
    if (item && item < EQUIPMENT_END &&
        (sale_rules & (PROTECT_LIMITED_STOCK | PROTECT_UNLISTED_EQUIPMENT_SALES))) {
        int limited = is_limited_stock(item);
        if (limited && (sale_rules & PROTECT_LIMITED_STOCK))
            return 0;
        if (!limited && (sale_rules & PROTECT_UNLISTED_EQUIPMENT_SALES) &&
            !(Pad_GetHeld() & SELECT_BUTTON) && !ItemMenu_GetItemListingFlag(item))
            return 0;
    }
    if ((sale_rules & PROTECT_RARE_CONSUMABLE_SALES) && is_shop_excluded_consumable(item) &&
        !(Pad_GetHeld() & SELECT_BUTTON))
        return 0;
    if ((sale_rules & PROTECT_READY_BAZAAR_LOOT) && item >= FIRST_LOOT && item <= LAST_LOOT &&
        !(Pad_GetHeld() & SELECT_BUTTON) && loot_is_needed_by_ready_recipe(item))
        return 0;
    return can_sell;
}

void gameplay_install_limited_stock_protection(void)
{
    sale_rules |= PROTECT_LIMITED_STOCK;
    khdays_route_ItemMenu_CanSellItem = can_sell_with_protection;
}

void gameplay_install_protect_ready_bazaar_loot(void)
{
    sale_rules |= PROTECT_READY_BAZAAR_LOOT;
    khdays_route_ItemMenu_CanSellItem = can_sell_with_protection;
}

void gameplay_install_protect_rare_consumable_sales(void)
{
    sale_rules |= PROTECT_RARE_CONSUMABLE_SALES;
    khdays_route_ItemMenu_CanSellItem = can_sell_with_protection;
}

void gameplay_install_protect_unlisted_equipment_sales(void)
{
    sale_rules |= PROTECT_UNLISTED_EQUIPMENT_SALES;
    khdays_route_ItemMenu_CanSellItem = can_sell_with_protection;
}
