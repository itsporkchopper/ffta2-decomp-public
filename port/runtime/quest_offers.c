#include "gameplay_qol.h"

#include <stdint.h>

#include "window.h"

extern void (*khdays_route_MenuWidget_StartEntryCountdown)(uint32_t entry);
extern void khdays_impl_MenuWidget_StartEntryCountdown(uint32_t entry);
extern khdays_ref MenuWidget_GetSavedEntryRecord(uint32_t entry);
extern khdays_ref SystemData_GetMenuEntryDefinition(int32_t entry);

enum {
    ENTRY_STATE_MASK = 0x0f, READY_TO_LIST = 1, LISTED = 2, REGULAR_QUEST = 2,
    EXTRA_OFFER_DAYS = 5,
};

static void start_longer_quest_offer(uint32_t entry)
{
    /* The first two saved bytes hold the state/result nibbles and countdown. */
    uint8_t *saved = window_host(MenuWidget_GetSavedEntryRecord(entry), 2);
    int starting_offer = (saved[0] & ENTRY_STATE_MASK) == READY_TO_LIST;
    khdays_impl_MenuWidget_StartEntryCountdown(entry);
    if (!starting_offer || (saved[0] & ENTRY_STATE_MASK) != LISTED || !saved[1])
        return;

    khdays_ref definition = SystemData_GetMenuEntryDefinition(entry);
    if (definition && *(const uint8_t *)window_host(definition, 1) == REGULAR_QUEST) {
        unsigned days = saved[1] + EXTRA_OFFER_DAYS;
        saved[1] = days > UINT8_MAX ? UINT8_MAX : days;
    }
}

void gameplay_install_longer_quest_offers(void)
{
    khdays_route_MenuWidget_StartEntryCountdown = start_longer_quest_offer;
}
