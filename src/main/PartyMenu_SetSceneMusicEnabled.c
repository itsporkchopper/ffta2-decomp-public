#include "types.h"

extern u8 gPartyMenuSceneMusicEnabledStorage;

void PartyMenu_SetSceneMusicEnabled(u8 sceneMusicEnabled)
{
    gPartyMenuSceneMusicEnabledStorage = sceneMusicEnabled;
}
