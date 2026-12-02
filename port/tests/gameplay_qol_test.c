#include <assert.h>
#include <stdint.h>
#include <stdio.h>

#include "gameplay_qol.h"
#include "window.h"

typedef struct {
    uint32_t unit;
    int16_t readiness;
    uint8_t counters[3], forced, current;
} OrderRecord;

enum {
    ITEM_TABLE = 0x100, LOOT_ITEM = 0x500, AP_SOURCE = 0x540, AP_RESULT = 0x5c0,
    RECIPE_GROUPS = 0x1000, RECIPES = 0x2400,
};
static union {
    OrderRecord order[3];
    uint8_t bytes[0x4000];
} memory;
static OrderRecord *const records = memory.order;
unsigned char *khdays_window = memory.bytes;
static const khdays_ref left = sizeof(OrderRecord), right = 2 * sizeof(OrderRecord);
static int manual_unit_forced_to_use_ai;
static int manual_unit_incapacitated;
static int have_recipe_tables = 1, output_listed, group_flag, equipment_listed;
static uint32_t held_buttons, event_state;
static int owned_loot[3];

extern int Battle_CompareUnitOrderRecords(khdays_ref, khdays_ref);
extern uint32_t ItemMenu_CheckSale(uint32_t item, uint32_t equipped, uint32_t owned);

void *window_host(khdays_ref reference, size_t size)
{
    assert(reference + size <= sizeof(memory.bytes));
    return khdays_window + reference;
}

int Unit_GetProperty(uint32_t unit, int property)
{
    if (property == 6)
        return 1; /* Has a unit type. */
    assert(property == 8);
    switch (unit) {
    case 1: return 1; /* Enemy. */
    case 2: return 4; /* Guest. */
    case 3: case 4: return 0;
    default: assert(0); return 0;
    }
}

int Unit_TestFlag(uint32_t unit, int flag)
{
    return unit == 4 && ((manual_unit_forced_to_use_ai && flag == 0x1e) ||
                         (manual_unit_incapacitated && flag == 0x18));
}

int Unit_TestFlagSafe(int32_t unit, int flag)
{
    return Unit_TestFlag(unit, flag);
}

int Unit_TestKoStatus(int32_t unit)
{
    (void)unit;
    return 0;
}

khdays_ref SystemData_GetTable(int table)
{
    switch (table) {
    case 16: return ITEM_TABLE;
    case 25: return have_recipe_tables ? RECIPE_GROUPS : 0;
    case 26: return have_recipe_tables ? RECIPES : 0;
    default: assert(0); return 0;
    }
}

khdays_ref SystemData_GetExtendedItemRecord(uint32_t item)
{
    assert(item >= 0x1af && item <= 0x1b2);
    return LOOT_ITEM;
}

int Inventory_GetOwnedCount(uint32_t item)
{
    assert(item >= 0x1af && item <= 0x1b1);
    return owned_loot[item - 0x1af];
}

int ItemMenu_GetItemListingFlag(uint32_t item)
{
    if (item == 8)
        return equipment_listed;

    assert(item == 1);
    return output_listed;
}

int SaveData_GetFlag(uint32_t flag)
{
    assert(flag == 9);
    return group_flag;
}

uint32_t EventScript_GetSavedEventState(void)
{
    return event_state;
}

uint32_t Pad_GetHeld(void)
{
    return held_buttons;
}

void khdays_impl_MenuWidget_DecodeEntryResultValues(khdays_ref source, khdays_ref result, int include_fourth)
{
    if (source && result) {
        uint16_t *values = window_host(result, 6);
        values[0] = 123;
        values[1] = memory.bytes[source + 0x4e];
        values[2] = include_fourth ? 42 : 17;
    }
}

void (*khdays_route_MenuWidget_DecodeEntryResultValues)(khdays_ref, khdays_ref, int) =
    khdays_impl_MenuWidget_DecodeEntryResultValues;

static void test_player_initiative(void)
{
    records[1] = (OrderRecord){.unit = 4, .readiness = 100};
    records[2] = (OrderRecord){.unit = 1, .readiness = 100};
    assert(Battle_CompareUnitOrderRecords(left, right) == 1);
    gameplay_install_player_initiative();
    assert(Battle_CompareUnitOrderRecords(left, right) == -1);
    assert(Battle_CompareUnitOrderRecords(right, left) == 1);
    assert(Battle_CompareUnitOrderRecords(left, left) == 0);

    records[2].unit = 2;
    assert(Battle_CompareUnitOrderRecords(left, right) == -1);
    manual_unit_forced_to_use_ai = 1;
    assert(Battle_CompareUnitOrderRecords(left, right) == 1);
    manual_unit_forced_to_use_ai = 0;
    manual_unit_incapacitated = 1;
    assert(Battle_CompareUnitOrderRecords(left, right) == 1);
    manual_unit_incapacitated = 0;

    records[2].unit = 3;
    assert(Battle_CompareUnitOrderRecords(left, right) == 1);
    records[2].unit = 1;
    records[1].readiness = records[2].readiness = 99;
    assert(Battle_CompareUnitOrderRecords(left, right) == 1);
    records[1].readiness = 117;
    records[2].readiness = 118;
    assert(Battle_CompareUnitOrderRecords(left, right) == 1);
    records[2].readiness = 117;
    assert(Battle_CompareUnitOrderRecords(left, right) == -1);

    records[2].forced = 1;
    assert(Battle_CompareUnitOrderRecords(left, right) == 1);
    records[2].forced = 0;
    records[2].current = 1;
    assert(Battle_CompareUnitOrderRecords(left, right) == 1);
}

static void test_limited_stock_protection(void)
{
    memory.bytes[ITEM_TABLE + 7 * 40 + 0x24] = 0x30; /* Sellable, limited stock. */
    memory.bytes[ITEM_TABLE + 8 * 40 + 0x24] = 0x10; /* Ordinary equipment. */
    memory.bytes[ITEM_TABLE + 9 * 40 + 0x24] = 0x20; /* Limited, already unsellable. */
    memory.bytes[LOOT_ITEM + 2] = 5;
    assert(ItemMenu_CheckSale(7, 0, 3) == 0);
    gameplay_install_limited_stock_protection();
    assert(ItemMenu_CheckSale(7, 0, 1) == 1);
    assert(ItemMenu_CheckSale(7, 0, 3) == 1);
    assert(ItemMenu_CheckSale(8, 0, 3) == 0);
    assert(ItemMenu_CheckSale(8, 1, 1) == 2);
    assert(ItemMenu_CheckSale(8, 0, 0) == 3);
    assert(ItemMenu_CheckSale(9, 0, 1) == 1);
    assert(ItemMenu_CheckSale(0x19c, 0, 3) == 0);
    assert(ItemMenu_CheckSale(0x1af, 0, 3) == 0);
    memory.bytes[LOOT_ITEM + 2] = 0;
    assert(ItemMenu_CheckSale(0x1af, 0, 3) == 1);
}

static void test_bazaar_loot_protection(void)
{
    uint16_t *group = window_host(RECIPE_GROUPS + 18 * 44, 44);
    uint16_t *recipe = window_host(RECIPES + 8, 8);
    group[0] = 4;
    group[1] = 9;
    group[2] = 1;
    recipe[0] = 0x1af;
    recipe[1] = 0x1b0;
    recipe[2] = 0x1b1;
    owned_loot[0] = owned_loot[1] = owned_loot[2] = 1;
    memory.bytes[LOOT_ITEM + 2] = 5;
    event_state = 4;
    group_flag = 1;

    assert(ItemMenu_CheckSale(0x1af, 0, 1) == 0);
    gameplay_install_protect_ready_bazaar_loot();
    assert(ItemMenu_CheckSale(0x1af, 0, 1) == 1);
    assert(ItemMenu_CheckSale(0x1b0, 0, 1) == 1);
    assert(ItemMenu_CheckSale(0x1b2, 0, 1) == 0);

    owned_loot[2] = 0;
    assert(ItemMenu_CheckSale(0x1af, 0, 1) == 0);
    owned_loot[2] = 1;
    event_state = 3;
    assert(ItemMenu_CheckSale(0x1af, 0, 1) == 0);
    event_state = 4;
    group_flag = 0;
    assert(ItemMenu_CheckSale(0x1af, 0, 1) == 0);
    group_flag = 1;
    output_listed = 1;
    assert(ItemMenu_CheckSale(0x1af, 0, 1) == 0);
    output_listed = 0;

    have_recipe_tables = 0;
    assert(ItemMenu_CheckSale(0x1af, 0, 1) == 0);
    have_recipe_tables = 1;
    held_buttons = 4;
    assert(ItemMenu_CheckSale(0x1af, 0, 1) == 0);
    assert(ItemMenu_CheckSale(7, 0, 1) == 1);
    memory.bytes[LOOT_ITEM + 2] = 0;
    assert(ItemMenu_CheckSale(0x1af, 0, 1) == 1);
}

static void test_rare_consumable_sales(void)
{
    held_buttons = 0;
    assert(ItemMenu_CheckSale(0x1a0, 0, 1) == 0);
    gameplay_install_protect_rare_consumable_sales();
    assert(ItemMenu_CheckSale(0x1a0, 0, 1) == 1);
    assert(ItemMenu_CheckSale(0x1a0, 0, 20) == 1);
    assert(ItemMenu_CheckSale(0x19f, 0, 2) == 1);
    assert(ItemMenu_CheckSale(0x1ab, 0, 1) == 1);
    assert(ItemMenu_CheckSale(0x1ae, 0, 1) == 1);
    assert(ItemMenu_CheckSale(0x19c, 0, 1) == 0);
    assert(ItemMenu_CheckSale(0x1aa, 0, 1) == 0);
    held_buttons = 4;
    assert(ItemMenu_CheckSale(0x1a0, 0, 20) == 0);
    assert(ItemMenu_CheckSale(7, 0, 1) == 1);
    held_buttons = 0;
    assert(ItemMenu_CheckSale(0x1a0, 0, 2) == 1);
}

static void test_unlisted_equipment_sales(void)
{
    held_buttons = 0;
    assert(ItemMenu_CheckSale(8, 0, 1) == 0);
    gameplay_install_protect_unlisted_equipment_sales();
    assert(ItemMenu_CheckSale(8, 0, 1) == 1);
    assert(ItemMenu_CheckSale(8, 0, 3) == 1);
    assert(ItemMenu_CheckSale(0x19c, 0, 1) == 0);
    held_buttons = 4;
    assert(ItemMenu_CheckSale(8, 0, 3) == 0);
    assert(ItemMenu_CheckSale(8, 1, 1) == 2);
    assert(ItemMenu_CheckSale(7, 0, 1) == 1);
    held_buttons = 0;
    equipment_listed = 1;
    assert(ItemMenu_CheckSale(8, 0, 3) == 0);
}

static void test_double_ap(void)
{
    uint16_t *values = window_host(AP_RESULT, 6);
    memory.bytes[AP_SOURCE + 0x4e] = 8;
    khdays_route_MenuWidget_DecodeEntryResultValues(AP_SOURCE, AP_RESULT, 1);
    assert(values[1] == 8);

    gameplay_install_double_ap();
    khdays_route_MenuWidget_DecodeEntryResultValues(AP_SOURCE, AP_RESULT, 1);
    assert(values[0] == 123 && values[1] == 16 && values[2] == 42);
    khdays_route_MenuWidget_DecodeEntryResultValues(0, AP_RESULT, 1);
    khdays_route_MenuWidget_DecodeEntryResultValues(AP_SOURCE, 0, 1);
    assert(values[1] == 16);
    memory.bytes[AP_SOURCE + 0x4e] = 0;
    khdays_route_MenuWidget_DecodeEntryResultValues(AP_SOURCE, AP_RESULT, 0);
    assert(values[0] == 123 && values[1] == 0 && values[2] == 17);
}

int main(void)
{
    test_player_initiative();
    test_limited_stock_protection();
    test_bazaar_loot_protection();
    test_rare_consumable_sales();
    test_unlisted_equipment_sales();
    test_double_ap();
    puts("gameplay QoL: OK");
    return 0;
}
