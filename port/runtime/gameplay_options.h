#ifndef PORT_GAMEPLAY_OPTIONS_H
#define PORT_GAMEPLAY_OPTIONS_H

#include <stdint.h>

typedef uint64_t GameplayOptions;

typedef struct {
    GameplayOptions specified;
    GameplayOptions values;
} GameplayOverrides;

typedef enum {
    GAMEPLAY_GROUP_presentation, GAMEPLAY_GROUP_battle, GAMEPLAY_GROUP_party,
    GAMEPLAY_GROUP_quests, GAMEPLAY_GROUP_shops, GAMEPLAY_GROUP_COUNT,
} GameplayOptionGroup;

enum {
#define GAMEPLAY_OPTION(id, flag, label, group, fallback, install) GAMEPLAY_##id,
#include "gameplay_options.def"
#undef GAMEPLAY_OPTION
    GAMEPLAY_OPTION_COUNT
};

typedef struct {
    const char *flag;
    const char *label;
    GameplayOptionGroup group;
} GameplayOption;

extern const GameplayOption gameplay_options[GAMEPLAY_OPTION_COUNT];

static inline GameplayOptions gameplay_option_bit(unsigned id)
{
    return UINT64_C(1) << id;
}

int gameplay_parse_option(const char *arg, GameplayOverrides *overrides);
GameplayOptions gameplay_resolve_options(GameplayOverrides saved, GameplayOverrides cli);
void gameplay_apply_options(GameplayOptions options);

#endif
