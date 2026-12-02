#ifndef FFTA2_PARTY_MENU_SCOPE_H
#define FFTA2_PARTY_MENU_SCOPE_H

#include <stdint.h>

#include "window.h"

extern uint32_t Scene_GetCurrentId(void);
extern khdays_ref Scene_GetPreviousState(void);
extern uint32_t PartyMenu_GetEntryMode(void);

static inline int gameplay_in_world_map_party(void)
{
    enum { PARTY_SCENE = 3, WORLD_MAP_SCENE = 4, ORDINARY_MENU = 0 };
    if (Scene_GetCurrentId() != PARTY_SCENE || PartyMenu_GetEntryMode() != ORDINARY_MENU)
        return 0;
    khdays_ref previous = Scene_GetPreviousState();
    return previous && *(const uint16_t *)window_host(previous, 2) == WORLD_MAP_SCENE;
}

#endif
