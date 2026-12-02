#include <assert.h>
#include <stdint.h>
#include <stdio.h>

#include "equipment_learning.h"
#include "gameplay_qol.h"

enum {
    WINDOW = 0x100, PARTY = 0x400, LIST = 0xa40, RENDER = 0xb80, STATE = 0xc20,
    BANK = STATE + 8, MESSAGE = 0x1700, NOTIFY = 0x1710, SCENE_BEFORE = 0x1720,
    ITEMS = 0x1800, UNIT = 0x1900, EQUIPMENT = 0x1a00, SELECT = 4,
};

static union { uint32_t words[0x2000 / 4]; uint8_t bytes[0x2000]; } memory;
static uint32_t scene = 3, mode, pressed = SELECT, held = SELECT, touch;
static int help_closed = 1, detail_transitioning, top;
static int stock_calls, cursor_moves, preview_events, selected;
static unsigned char earned = 7;
static LearningRow *learning_rows;

void *window_host(khdays_ref ref, size_t size)
{
    if (ref == 0x3000) {
        assert(size == sizeof(*learning_rows));
        return learning_rows;
    }
    assert(ref + size <= sizeof(memory));
    return memory.bytes + ref;
}

static uint32_t *word(khdays_ref ref) { return window_host(ref, 4); }
static uint16_t *half(khdays_ref ref) { return window_host(ref, 2); }
static uint8_t *byte(khdays_ref ref) { return window_host(ref, 1); }

khdays_ref khdays_reference(const void *pointer)
{
    learning_rows = (LearningRow *)pointer;
    return 0x3000;
}

uint32_t Scene_GetCurrentId(void) { return scene; }
khdays_ref Scene_GetPreviousState(void) { return SCENE_BEFORE; }
uint32_t PartyMenu_GetEntryMode(void) { return mode; }
uint32_t Pad_GetPressed(void) { return pressed; }
uint32_t Pad_GetHeld(void) { return held; }
uint32_t Touch_GetFlags(void) { return touch; }
int32_t HelpWindow_IsClosed(void) { return help_closed; }
int32_t ItemInfo_IsDetailTransitioning(void) { return detail_transitioning; }

khdays_ref PartyMenu_GetSelectedEntry(khdays_ref window)
{
    assert(window == WINDOW);
    return UNIT;
}

uint32_t Unit_GetProperty(khdays_ref unit, int32_t property)
{
    assert(unit == UNIT && property == 0x25);
    return EQUIPMENT;
}

uint32_t ItemAbility_BuildLearningRows(khdays_ref unit, uint32_t item, uint32_t capacity, khdays_ref rows)
{
    assert(unit == UNIT && capacity == LEARNING_ROWS_PER_ITEM);
    assert(item == 0x16 || item == 0x17 || item == 0x19);
    *(LearningRow *)window_host(rows, sizeof(*learning_rows)) =
        (LearningRow){.stock_eligible = item != 0x19, .has_progress = 1, .limit = 50, .earned = earned};
    return 1;
}

int32_t UiList_GetTopRowStartIndex(khdays_ref list)
{
    assert(list == LIST);
    return top;
}

int32_t khdays_impl_PartyMenu_HandleBankedListMessage(khdays_ref window, khdays_ref message)
{
    assert(window == WINDOW);
    ++stock_calls;
    if (message == NOTIFY) {
        assert(*word(message) == 13 && *word(message + 4) == 0x8000);
        ++preview_events;
    } else {
        assert(message == MESSAGE);
    }
    return 17;
}

int32_t (*khdays_route_PartyMenu_HandleBankedListMessage)(khdays_ref, khdays_ref) =
    khdays_impl_PartyMenu_HandleBankedListMessage;

void UiList_SetScrollAndSelection(khdays_ref list, int32_t first, int32_t index, int32_t notify)
{
    assert(list == LIST && stock_calls == 1 && first <= top && first <= index && notify == 1);
    top = first;
    *half(LIST + 0xa4) = index - top;
    selected = index;
    ++cursor_moves;
    assert(khdays_route_PartyMenu_HandleBankedListMessage(WINDOW, NOTIFY) == 17);
}

static void new_input(int expected_index)
{
    stock_calls = cursor_moves = preview_events = 0;
    assert(khdays_route_PartyMenu_HandleBankedListMessage(WINDOW, MESSAGE) == 17);
    assert(*half(EQUIPMENT) == 0x18);
    assert(selected == expected_index);
    assert(cursor_moves == preview_events && stock_calls == 1 + preview_events);
}

static void init(void)
{
    *half(SCENE_BEFORE) = 4;
    *byte(WINDOW + 0x62) = 3;
    *word(WINDOW + 0x78) = 4;
    *word(WINDOW + 0x7c) = LIST;
    *word(WINDOW + 0x84) = PARTY;
    *word(WINDOW + 0x218) = STATE;
    *half(PARTY + 0x5ec) = 0xe;
    *word(PARTY + 0x620) = 2; /* Stock keeps the current view request pending until its window closes. */
    *word(LIST + 0x7c) = RENDER;
    *word(LIST + 0x80) = WINDOW;
    *half(LIST + 0x9e) = 1;
    *half(LIST + 0xa0) = 5;
    *word(LIST + 0xc4) = 0x30;
    *byte(STATE + 1) = 1;
    *half(BANK + 0x990) = 5;
    *half(EQUIPMENT) = 0x18;
    *word(MESSAGE) = 12;
    *word(NOTIFY) = 13;
    *word(NOTIFY + 4) = 0x8000;

    const uint16_t items[] = {0x16, 0x18, 0x19, 0x16, 0x17};
    const uint8_t order[] = {1, 3, 0, 2, 4};
    for (unsigned i = 0; i < sizeof(order); ++i) {
        *half(ITEMS + 2 * i) = items[i];
        *word(BANK + 16 * i) = ITEMS + 2 * i;
        *word(BANK + 16 * i + 12) = i != 3;
        *byte(BANK + 0x900 + i) = order[i];
    }
}

int main(void)
{
    init();
    new_input(0);
    assert(!cursor_moves);
    gameplay_install_find_training_gear();
    new_input(2);
    assert(cursor_moves == 1);
    new_input(4);
    top = 3;
    *half(LIST + 0xa4) = 1;
    new_input(2);
    assert(top == 2);

    earned = 0;
    new_input(2);
    earned = 0x87;
    new_input(2);
    earned = 7;
    pressed = SELECT | 1;
    new_input(2);
    pressed = SELECT;
    held = SELECT | 2;
    new_input(2);
    held = SELECT;
    touch = 2;
    new_input(2);
    touch = 0;
    help_closed = 0;
    new_input(2);
    help_closed = 1;
    *word(PARTY + 0x620) = 3;
    new_input(2);
    *word(PARTY + 0x620) = 2;
    detail_transitioning = 1;
    new_input(2);
    detail_transitioning = 0;

    mode = 1;
    new_input(2);
    mode = 0;
    *byte(STATE + 3) = 1;
    new_input(2);
    *byte(STATE + 3) = 0;
    *word(WINDOW + 0x21c) = 1 << 15;
    new_input(2);
    *word(WINDOW + 0x21c) = 0;
    *word(LIST + 0xc4) = 0x20;
    new_input(2);
    puts("Find training gear: OK");
    return 0;
}
