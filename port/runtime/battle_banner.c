#include "gameplay_qol.h"

#include <stdint.h>

#include "window.h"

extern void (*khdays_route_UiWindow_BuildBattleStartBannerSequence)(khdays_ref);
extern void khdays_impl_UiWindow_BuildBattleStartBannerSequence(khdays_ref banner);

enum {
    COMMAND_BUFFER = 0x9c, COMMAND_COUNT = 0xa0, BANNER_INPUT_INDEX = 6,
    WAIT_FOR_INPUT = 6, WAIT_FOR_INPUT_OR_TIMEOUT = 7, CONFIRM_OR_CANCEL = 3,
    AUTO_ADVANCE_FRAMES = 45,
};

typedef struct {
    uint8_t opcode, padding[3];
    uint32_t operand;
} SequenceCommand;

_Static_assert(sizeof(SequenceCommand) == 8, "DS sequence command layout");

static void build_auto_advance_banner(khdays_ref banner)
{
    khdays_impl_UiWindow_BuildBattleStartBannerSequence(banner);
    uint8_t count = *(const uint8_t *)window_host(banner + COMMAND_COUNT, sizeof(count));
    khdays_ref commands = *(const khdays_ref *)window_host(banner + COMMAND_BUFFER, sizeof(commands));
    if (!commands || count <= BANNER_INPUT_INDEX)
        return;

    SequenceCommand *wait = window_host(commands + BANNER_INPUT_INDEX * sizeof(*wait), sizeof(*wait));
    if (wait->opcode == WAIT_FOR_INPUT && wait->operand == CONFIRM_OR_CANCEL) {
        wait->opcode = WAIT_FOR_INPUT_OR_TIMEOUT;
        wait->operand = (AUTO_ADVANCE_FRAMES << 16) | CONFIRM_OR_CANCEL;
    }
}

void gameplay_install_auto_advance_battle_banner(void)
{
    khdays_route_UiWindow_BuildBattleStartBannerSequence = build_auto_advance_banner;
}
