#include "gameplay_qol.h"

#include <stdint.h>

#include "window.h"

extern int (*khdays_route_SystemData_PollLoads)(void);
extern int khdays_impl_SystemData_PollLoads(void);
extern khdays_ref SystemData_GetTable(uint32_t table);

enum {
    QUEST_TABLE = 11, QUEST_COUNT = 512, QUEST_SIZE = 100,
    REGULAR_QUEST = 2, QUEST_TYPE = 0, OFFER_DAYS = 0x0d,
    DURATION_DAYS = 0x10, FAILURE_COOLDOWN = 0x11, FIRST_SPECIAL_COOLDOWN = 0xfd,
    EXTRA_DEADLINE_DAYS = 5, MAX_RETRY_DAYS_REMOVED = 10,
    LONGER_DEADLINES = 1, SHORTER_RETRIES = 2,
};

static unsigned quest_rules;

static void apply_quest_rules(khdays_ref table)
{
    uint8_t (*entries)[QUEST_SIZE] = window_host(table, QUEST_COUNT * QUEST_SIZE);
    for (unsigned i = 0; i < QUEST_COUNT; ++i) {
        uint8_t *entry = entries[i];
        if (entry[QUEST_TYPE] != REGULAR_QUEST)
            continue;
        if ((quest_rules & LONGER_DEADLINES) && entry[DURATION_DAYS]) {
            unsigned days = entry[DURATION_DAYS] + EXTRA_DEADLINE_DAYS;
            entry[DURATION_DAYS] = days > UINT8_MAX ? UINT8_MAX : days;
        }
        unsigned retry_days = entry[FAILURE_COOLDOWN];
        if ((quest_rules & SHORTER_RETRIES) && entry[OFFER_DAYS] &&
            retry_days > 1 && retry_days < FIRST_SPECIAL_COOLDOWN) {
            unsigned reduction = retry_days / 2;
            if (reduction > MAX_RETRY_DAYS_REMOVED)
                reduction = MAX_RETRY_DAYS_REMOVED;
            entry[FAILURE_COOLDOWN] = retry_days - reduction;
        }
    }
}

static int poll_with_quest_rules(void)
{
    khdays_ref before = SystemData_GetTable(QUEST_TABLE);
    int complete = khdays_impl_SystemData_PollLoads();
    if (!before) {
        /* A finished quest table becomes readable even if another table is pending. */
        khdays_ref table = SystemData_GetTable(QUEST_TABLE);
        if (table)
            apply_quest_rules(table);
    }
    return complete;
}

void gameplay_install_longer_quest_deadlines(void)
{
    quest_rules |= LONGER_DEADLINES;
    khdays_route_SystemData_PollLoads = poll_with_quest_rules;
}

void gameplay_install_shorter_quest_retries(void)
{
    quest_rules |= SHORTER_RETRIES;
    khdays_route_SystemData_PollLoads = poll_with_quest_rules;
}
