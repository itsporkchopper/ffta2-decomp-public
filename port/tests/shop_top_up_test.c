#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "gameplay_qol.h"
#include "window.h"

enum {
    CONTROL = 0x02132410, LIST = CONTROL + 0x100, PANEL = CONTROL + 0xc00,
    SELECTOR = CONTROL + 0xf00, MESSAGE = CONTROL + 0x1200,
    POTION = 0x19c, SELECT = 4, BUY = 0, SELL = 1, EQUIPMENT = 2,
};

static uint8_t memory[0x1300];
static uint32_t pressed, held, owned = 2, gil = 500, price = 30;
static int listed = 1, events, quantity_calls;

void *window_host(khdays_ref address, size_t size)
{
    assert(address >= CONTROL && address - CONTROL + size <= sizeof(memory));
    return memory + (address - CONTROL);
}

static void write32(khdays_ref address, uint32_t value)
{
    memcpy(window_host(address, sizeof(value)), &value, sizeof(value));
}

static void write16(khdays_ref address, uint16_t value)
{
    memcpy(window_host(address, sizeof(value)), &value, sizeof(value));
}

static uint8_t *byte(khdays_ref address)
{
    return window_host(address, 1);
}

uint32_t Pad_GetPressed(void) { return pressed; }
uint32_t Pad_GetHeld(void) { return held; }

int Inventory_GetOwnedCount(uint32_t item)
{
    assert(item == POTION);
    return owned;
}

int ItemMenu_IsItemListed(uint32_t item, int category)
{
    assert(item == POTION || item == 0x19f);
    assert(category == 7);
    return item == POTION && listed;
}

uint32_t ItemMenu_GetBuyPrice(uint32_t item)
{
    assert(item == POTION);
    return price;
}

uint32_t ItemMenu_CheckPurchase(uint32_t item, uint32_t cost, uint32_t owned_quantity)
{
    assert(item == POTION && owned_quantity == owned);
    return cost > gil || owned_quantity >= 99;
}

int khdays_impl_ItemMenu_HandleItemListEvent(khdays_ref panel, khdays_ref message)
{
    assert(panel == PANEL && message == MESSAGE);
    ++events;
    return 7;
}

void khdays_impl_ItemMenu_SetQuantity(uint32_t quantity)
{
    ++quantity_calls;
    *byte(SELECTOR + 0x1c1) = quantity;
}

int (*khdays_route_ItemMenu_HandleItemListEvent)(khdays_ref, khdays_ref) =
    khdays_impl_ItemMenu_HandleItemListEvent;
void (*khdays_route_ItemMenu_SetQuantity)(uint32_t) = khdays_impl_ItemMenu_SetQuantity;

static void event(uint32_t kind)
{
    int before = events;
    write32(MESSAGE, kind);
    assert(khdays_route_ItemMenu_HandleItemListEvent(PANEL, MESSAGE) == 7);
    assert(events == before + 1);
}

static void select_quantity(uint8_t input, uint8_t expected)
{
    int before = quantity_calls;
    *byte(PANEL + 0x8c) = input;
    khdays_route_ItemMenu_SetQuantity(input);
    assert(quantity_calls == before + 1);
    assert(*byte(PANEL + 0x8c) == expected && *byte(SELECTOR + 0x1c1) == expected);
}

int main(void)
{
    write32(CONTROL + 8, LIST);
    write32(CONTROL + 0x18, SELECTOR);
    write32(LIST, 2);
    write32(LIST + 4, BUY);
    write32(LIST + 0xa0c, LIST + 8);
    write16(LIST + 8, POTION);
    write16(SELECTOR + 0x1c2, POTION);
    *byte(SELECTOR + 0x1c0) = 1;
    pressed = held = SELECT;
    event(5);
    select_quantity(1, 1);

    gameplay_install_shop_consumable_top_up();
    select_quantity(1, 1);
    event(5);
    select_quantity(1, 8);
    pressed = 0;
    select_quantity(8, 8);
    pressed = SELECT;

    gil = 95;
    select_quantity(1, 3);
    gil = 29;
    select_quantity(1, 1);
    price = 0;
    select_quantity(1, 8);
    price = 30;
    gil = 500;
    owned = 12;
    select_quantity(4, 4);
    owned = 2;

    held = SELECT | 0x40;
    select_quantity(4, 4);
    held = SELECT;
    write32(LIST, 3);
    select_quantity(4, 4);
    write32(LIST, 2);
    *byte(SELECTOR + 0x1c0) = 0;
    select_quantity(4, 4);
    *byte(SELECTOR + 0x1c0) = 1;
    write32(LIST + 4, SELL);
    select_quantity(4, 4);
    write32(LIST + 4, EQUIPMENT);
    select_quantity(4, 4);
    write32(LIST + 4, BUY);
    write16(SELECTOR + 0x1c2, 0x19d);
    select_quantity(4, 4);
    write16(SELECTOR + 0x1c2, POTION);
    listed = 0;
    select_quantity(4, 4);
    listed = 1;
    write16(LIST + 8, 0x16);
    write16(SELECTOR + 0x1c2, 0x16);
    select_quantity(1, 1);
    write16(LIST + 8, 0x19f);
    write16(SELECTOR + 0x1c2, 0x19f);
    select_quantity(1, 1);
    write16(LIST + 8, POTION);
    write16(SELECTOR + 0x1c2, POTION);

    event(4);
    select_quantity(1, 1);
    event(5);
    select_quantity(1, 8);
    event(2);
    select_quantity(1, 1);
    puts("Shop consumable top-up: OK");
    return 0;
}
