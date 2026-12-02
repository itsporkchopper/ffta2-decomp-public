#include "gameplay_options.h"

#include <string.h>

#include "gameplay_qol.h"

_Static_assert(GAMEPLAY_OPTION_COUNT <= 64, "gameplay options must fit in a mask");

const GameplayOption gameplay_options[GAMEPLAY_OPTION_COUNT] = {
#define GAMEPLAY_OPTION(id, flag, label, group, fallback, install) \
    [GAMEPLAY_##id] = {flag, label, GAMEPLAY_GROUP_##group},
#include "gameplay_options.def"
#undef GAMEPLAY_OPTION
};

int gameplay_parse_option(const char *arg, GameplayOverrides *overrides)
{
    if (strncmp(arg, "--", 2))
        return 0;
    const char *flag = arg + 2;
    int enabled = strncmp(flag, "no-", 3) != 0;
    if (!enabled)
        flag += 3;
    for (unsigned i = 0; i < GAMEPLAY_OPTION_COUNT; ++i) {
        if (strcmp(flag, gameplay_options[i].flag))
            continue;
        GameplayOptions bit = gameplay_option_bit(i);
        overrides->specified |= bit;
        overrides->values = enabled ? overrides->values | bit : overrides->values & ~bit;
        return 1;
    }
    return 0;
}

GameplayOptions gameplay_resolve_options(GameplayOverrides saved, GameplayOverrides cli)
{
    GameplayOptions defaults = 0;
#define GAMEPLAY_OPTION(id, flag, label, group, fallback, install) \
    if (fallback) defaults |= gameplay_option_bit(GAMEPLAY_##id);
#include "gameplay_options.def"
#undef GAMEPLAY_OPTION
    GameplayOptions preferred = (defaults & ~saved.specified) | (saved.values & saved.specified);
    return (preferred & ~cli.specified) | (cli.values & cli.specified);
}

void gameplay_apply_options(GameplayOptions options)
{
#define GAMEPLAY_OPTION(id, flag, label, group, fallback, install) \
    if (options & gameplay_option_bit(GAMEPLAY_##id)) install();
#include "gameplay_options.def"
#undef GAMEPLAY_OPTION
}
