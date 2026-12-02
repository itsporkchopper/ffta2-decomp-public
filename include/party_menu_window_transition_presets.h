#ifndef PARTY_MENU_WINDOW_TRANSITION_PRESETS_H
#define PARTY_MENU_WINDOW_TRANSITION_PRESETS_H

#include "types.h"

typedef struct {
    u16 durationFrames;
    s16 xOffset;
    s16 yOffset;
    u8 opacityScalingEnabled;
    u8 reserved07;
} PartyMenuWindowTransitionSlot;

typedef struct {
    PartyMenuWindowTransitionSlot slots[2];
} PartyMenuWindowTransitionPreset;

extern const PartyMenuWindowTransitionPreset gPartyMenuPositiveXTransitionPreset[5];
extern const PartyMenuWindowTransitionPreset gPartyMenuNegativeXTransitionPreset;
extern const PartyMenuWindowTransitionPreset gPartyMenuNegativeYTransitionPreset;
extern const PartyMenuWindowTransitionPreset gPartyMenuBankedListTransitionPreset;
extern const PartyMenuWindowTransitionPreset gPartyMenuBankedPanelPositiveYTransitionPreset;
extern const PartyMenuWindowTransitionPreset *gPartyMenuWindowTransitionPresets[5];

#endif
