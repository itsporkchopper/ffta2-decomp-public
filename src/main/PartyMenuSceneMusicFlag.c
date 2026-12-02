#include "types.h"


typedef struct {
    u8 musicEnabled;
    u8 reserved[3];
} PartyMenuSceneMusicFlag;

PartyMenuSceneMusicFlag gPartyMenuSceneMusicEnabledStorage = { 1, { 0, 0, 0 } };
