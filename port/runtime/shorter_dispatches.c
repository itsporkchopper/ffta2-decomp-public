#include "gameplay_qol.h"

#include <stdint.h>

#include "window.h"

extern uint32_t (*khdays_route_MenuWidget_GetEntryInitialDayCountdown)(uint32_t);
extern uint32_t khdays_impl_MenuWidget_GetEntryInitialDayCountdown(uint32_t entry);
extern khdays_ref SystemData_GetMenuEntryDefinition(int32_t entry);

enum { ENTRY_TYPE = 0, REGULAR_QUEST = 2, DISPATCH_ALLOWED = 0x2a };

static uint32_t shorter_dispatch_countdown(uint32_t entry)
{
    uint32_t days = khdays_impl_MenuWidget_GetEntryInitialDayCountdown(entry);
    if (days < 2)
        return days;

    khdays_ref definition = SystemData_GetMenuEntryDefinition(entry);
    if (!definition)
        return days;

    /* Scripted assignments are outside the manual dispatch eligibility gate. */
    const uint8_t *quest = window_host(definition, DISPATCH_ALLOWED + 1);
    if (quest[ENTRY_TYPE] == REGULAR_QUEST && quest[DISPATCH_ALLOWED])
        return (days + 1) / 2;
    return days;
}

void gameplay_install_shorter_dispatches(void)
{
    khdays_route_MenuWidget_GetEntryInitialDayCountdown = shorter_dispatch_countdown;
}
