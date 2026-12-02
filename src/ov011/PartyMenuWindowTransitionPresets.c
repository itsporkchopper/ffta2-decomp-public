#include "party_menu_window_transition_presets.h"

const PartyMenuWindowTransitionPreset *gPartyMenuWindowTransitionPresets[5] = {
    &gPartyMenuPositiveXTransitionPreset[0],
    &gPartyMenuNegativeXTransitionPreset,
    &gPartyMenuNegativeYTransitionPreset,
    &gPartyMenuBankedListTransitionPreset,
    &gPartyMenuBankedPanelPositiveYTransitionPreset,
};
