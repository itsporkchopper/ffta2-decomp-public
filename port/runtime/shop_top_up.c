#include "gameplay_qol.h"

#include <stdint.h>

#include "window.h"

extern int (*khdays_route_ItemMenu_HandleItemListEvent)(khdays_ref panel, khdays_ref message);
extern int khdays_impl_ItemMenu_HandleItemListEvent(khdays_ref panel, khdays_ref message);
extern void (*khdays_route_ItemMenu_SetQuantity)(uint32_t quantity);
extern void khdays_impl_ItemMenu_SetQuantity(uint32_t quantity);
extern uint32_t Pad_GetPressed(void);
extern uint32_t Pad_GetHeld(void);
extern int Inventory_GetOwnedCount(uint32_t item);
extern int ItemMenu_IsItemListed(uint32_t item, int category);
extern uint32_t ItemMenu_GetBuyPrice(uint32_t item);
extern uint32_t ItemMenu_CheckPurchase(uint32_t item, uint32_t cost, uint32_t owned);

enum {
    ITEM_MENU_CONTROL = 0x02132410,
    CONTROL_ITEM_LIST = 8, CONTROL_QUANTITY_SELECTOR = 0x18,
    LIST_MODE = 4, LIST_SELECTED_ITEM = 0xa0c,
    BUY_MODE = 0, CHOOSING_QUANTITY = 2,
    PANEL_QUANTITY = 0x8c, SELECTOR_READY = 0x1c0, SELECTOR_ITEM = 0x1c2,
    PANEL_OPENED = 5, PANEL_CLOSING = 4, PANEL_DESTROYED = 2,
    FIRST_CONSUMABLE = 0x19c, CONSUMABLE_END = 0x1af, CONSUMABLE_CATEGORY = 7,
    SELECT_BUTTON = 4, RESTOCK_TOTAL = 10,
};

static khdays_ref buy_list;
static khdays_ref buy_panel;

static uint32_t read_word(khdays_ref address)
{
    return *(const uint32_t *)window_host(address, sizeof(uint32_t));
}

static uint16_t read_item(khdays_ref address)
{
    return *(const uint16_t *)window_host(address, sizeof(uint16_t));
}

static int track_buy_panel(khdays_ref panel, khdays_ref message)
{
    uint32_t event = read_word(message);
    if (event == PANEL_OPENED) {
        khdays_ref list = read_word(ITEM_MENU_CONTROL + CONTROL_ITEM_LIST);
        buy_list = list && read_word(list + LIST_MODE) == BUY_MODE ? list : 0;
        buy_panel = buy_list ? panel : 0;
    } else if (panel == buy_panel && (event == PANEL_CLOSING || event == PANEL_DESTROYED)) {
        buy_list = 0;
        buy_panel = 0;
    }
    return khdays_impl_ItemMenu_HandleItemListEvent(panel, message);
}

static uint32_t affordable_top_up(uint32_t item)
{
    int owned = Inventory_GetOwnedCount(item);
    if (owned < 0 || owned >= RESTOCK_TOTAL)
        return 0;

    uint32_t price = ItemMenu_GetBuyPrice(item);
    uint32_t quantity = RESTOCK_TOTAL - owned;
    while (quantity && ItemMenu_CheckPurchase(item, price * quantity, owned))
        --quantity;
    return quantity;
}

static uint32_t selected_top_up_item(void)
{
    if (!buy_panel || buy_list != read_word(ITEM_MENU_CONTROL + CONTROL_ITEM_LIST) ||
        read_word(buy_list) != CHOOSING_QUANTITY || read_word(buy_list + LIST_MODE) != BUY_MODE)
        return 0;

    khdays_ref selector = read_word(ITEM_MENU_CONTROL + CONTROL_QUANTITY_SELECTOR);
    khdays_ref selection = read_word(buy_list + LIST_SELECTED_ITEM);
    if (!selector || !selection || *(const uint8_t *)window_host(selector + SELECTOR_READY, 1) != 1)
        return 0;

    uint32_t item = read_item(selection);
    if (item < FIRST_CONSUMABLE || item >= CONSUMABLE_END || item != read_item(selector + SELECTOR_ITEM) ||
        !ItemMenu_IsItemListed(item, CONSUMABLE_CATEGORY))
        return 0;
    return item;
}

static void set_quantity_with_top_up(uint32_t quantity)
{
    if (Pad_GetPressed() == SELECT_BUTTON && Pad_GetHeld() == SELECT_BUTTON) {
        uint32_t item = selected_top_up_item();
        if (item) {
            uint8_t *pending_quantity = window_host(buy_panel + PANEL_QUANTITY, 1);
            uint32_t top_up = *pending_quantity == quantity ? affordable_top_up(item) : 0;
            if (top_up) {
                /* The list owns the transaction quantity. The setter updates its display. */
                *pending_quantity = top_up;
                quantity = top_up;
            }
        }
    }
    khdays_impl_ItemMenu_SetQuantity(quantity);
}

void gameplay_install_shop_consumable_top_up(void)
{
    khdays_route_ItemMenu_HandleItemListEvent = track_buy_panel;
    khdays_route_ItemMenu_SetQuantity = set_quantity_with_top_up;
}
