#include "types.h"

extern u8 gPartyMenuSceneMusicEnabledStorage;

u8 PartyMenu_IsSceneMusicEnabled(void)
{
    return gPartyMenuSceneMusicEnabledStorage;
}
