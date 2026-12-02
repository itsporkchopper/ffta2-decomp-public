#include "equipment_learning.h"
#include "gameplay_qol.h"
#include "party_menu_scope.h"

extern int32_t khdays_impl_PartyMenu_HandleBankedListMessage(khdays_ref window, khdays_ref message);
extern int32_t (*khdays_route_PartyMenu_HandleBankedListMessage)(khdays_ref window, khdays_ref message);
extern khdays_ref PartyMenu_GetSelectedEntry(khdays_ref window);
extern uint32_t Unit_GetProperty(khdays_ref unit, int32_t property);
extern int32_t UiList_GetTopRowStartIndex(khdays_ref list);
extern void UiList_SetScrollAndSelection(khdays_ref list, int32_t top, int32_t selected, int32_t notify);
extern int32_t HelpWindow_IsClosed(void);
extern int32_t ItemInfo_IsDetailTransitioning(void);
extern uint32_t Pad_GetPressed(void);
extern uint32_t Pad_GetHeld(void);
extern uint32_t Touch_GetFlags(void);

enum {
    INPUT_MESSAGE = 12, SELECT_BUTTON = 4, EQUIPMENT_VIEW = 0xe,
    EQUIPPED_ITEMS = 0x25, EQUIPMENT_SLOTS = 5, EQUIPMENT_BANK = 0, MAX_BANKS = 8, MAX_ROWS = 0x90,
    OBJECT_TRANSITION_STATE = 0x62, OBJECT_FLAGS = 0x78, OBJECT_VISIBLE = 4, OBJECT_SHOWN = 3,
    BANK_WINDOW_LIST = 0x7c, BANK_WINDOW_PARTY = 0x84, BANK_WINDOW_HELP_CLOSING = 0x1fc,
    BANK_WINDOW_STATE = 0x218, BANK_WINDOW_FLAGS = 0x21c, BANK_WINDOW_BUSY = 0x3f000,
    PARTY_VIEW = 0x5ec, PARTY_FLAGS = 0x620, PARTY_HELP_SHOWN = 1,
    LIST_RENDER_OBJECT = 0x7c, LIST_OWNER = 0x80, LIST_COLUMNS = 0x9e,
    LIST_ITEM_COUNT = 0xa0, LIST_CURSOR_ROW = 0xa4, LIST_FLAGS = 0xc4,
    LIST_CAN_TAKE_INPUT = 0x30, BANKS_OFFSET = 8, EQUIPMENT_ALLOWED = 1,
};

typedef struct {
    khdays_ref inventory;
    uint32_t item_name, checks, flags;
} EquipmentRow;

typedef struct {
    EquipmentRow rows[MAX_ROWS];
    uint8_t order[MAX_ROWS];
    int16_t row_count, reorder_index, top_index, selected_index;
} EquipmentBank;

typedef struct {
    int8_t bank_index, bank_count, slot;
    uint8_t content_mode;
} EquipmentBankSelection;

_Static_assert(sizeof(EquipmentRow) == 0x10 && sizeof(EquipmentBank) == 0x998,
               "DS banked equipment list layout");

static int equipment_list_ready(khdays_ref window, khdays_ref party, khdays_ref list)
{
    return party && list &&
           *(const uint16_t *)window_host(party + PARTY_VIEW, 2) == EQUIPMENT_VIEW &&
           !(*(const uint32_t *)window_host(party + PARTY_FLAGS, 4) & PARTY_HELP_SHOWN) &&
           *(const uint8_t *)window_host(window + OBJECT_TRANSITION_STATE, 1) == OBJECT_SHOWN &&
           (*(const uint32_t *)window_host(window + OBJECT_FLAGS, 4) & OBJECT_VISIBLE) &&
           !*(const uint8_t *)window_host(window + BANK_WINDOW_HELP_CLOSING, 1) &&
           !(*(const uint32_t *)window_host(window + BANK_WINDOW_FLAGS, 4) & BANK_WINDOW_BUSY) &&
           (*(const uint32_t *)window_host(list + LIST_FLAGS, 4) & LIST_CAN_TAKE_INPUT) == LIST_CAN_TAKE_INPUT &&
           *(const khdays_ref *)window_host(list + LIST_RENDER_OBJECT, 4) &&
           *(const khdays_ref *)window_host(list + LIST_OWNER, 4) == window &&
           *(const int16_t *)window_host(list + LIST_COLUMNS, 2) == 1 &&
           HelpWindow_IsClosed() && ItemInfo_IsDetailTransitioning() != 1;
}

static void focus_training_gear(khdays_ref window, khdays_ref list, khdays_ref state)
{
    const EquipmentBankSelection *choice = window_host(state, sizeof(*choice));
    if (choice->content_mode != EQUIPMENT_BANK || choice->bank_index < 0 ||
        choice->bank_index >= choice->bank_count || choice->bank_count > MAX_BANKS ||
        choice->slot < 0 || choice->slot >= EQUIPMENT_SLOTS)
        return;

    const EquipmentBank *bank = window_host(state + BANKS_OFFSET + choice->bank_index * sizeof(*bank), sizeof(*bank));
    int count = bank->row_count;
    int top = UiList_GetTopRowStartIndex(list);
    int selected = top + *(const int16_t *)window_host(list + LIST_CURSOR_ROW, 2);
    if (count <= 1 || count > MAX_ROWS || count != *(const int16_t *)window_host(list + LIST_ITEM_COUNT, 2) ||
        top < 0 || selected < 0 || selected >= count)
        return;

    khdays_ref unit = PartyMenu_GetSelectedEntry(window);
    khdays_ref equipment = unit ? Unit_GetProperty(unit, EQUIPPED_ITEMS) : 0;
    if (!equipment)
        return;
    const uint16_t item_in_slot = *(const uint16_t *)window_host(equipment + choice->slot * sizeof(uint16_t), 2);

    for (int offset = 1; offset < count; ++offset) {
        int index = (selected + offset) % count;
        unsigned row_index = bank->order[index];
        if (row_index >= MAX_ROWS)
            continue;
        const EquipmentRow *row = &bank->rows[row_index];
        if (!row->inventory || !(row->flags & EQUIPMENT_ALLOWED))
            continue;

        uint16_t item = *(const uint16_t *)window_host(row->inventory, 2);
        if (item != item_in_slot && equipment_teaches_started_ability(unit, item)) {
            UiList_SetScrollAndSelection(list, index < top ? index : top, index, 1);
            return;
        }
    }
}

static int32_t check_training_gear_input(khdays_ref window, khdays_ref message)
{
    int32_t result = khdays_impl_PartyMenu_HandleBankedListMessage(window, message);
    if (!message || *(const int32_t *)window_host(message, 4) != INPUT_MESSAGE ||
        Pad_GetPressed() != SELECT_BUTTON || Pad_GetHeld() != SELECT_BUTTON || Touch_GetFlags() ||
        !gameplay_in_world_map_party())
        return result;

    khdays_ref list = *(const khdays_ref *)window_host(window + BANK_WINDOW_LIST, 4);
    khdays_ref party = *(const khdays_ref *)window_host(window + BANK_WINDOW_PARTY, 4);
    khdays_ref state = *(const khdays_ref *)window_host(window + BANK_WINDOW_STATE, 4);
    if (state && equipment_list_ready(window, party, list))
        focus_training_gear(window, list, state);
    return result;
}

void gameplay_install_find_training_gear(void)
{
    khdays_route_PartyMenu_HandleBankedListMessage = check_training_gear_input;
}
