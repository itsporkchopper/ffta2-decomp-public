#include "party_menu_window_transition_presets.h"

// linker-alias: gPartyMenuNegativeXTransitionPreset gPartyMenuPositiveXTransitionPreset 16 .rodata
// linker-alias: gPartyMenuNegativeYTransitionPreset gPartyMenuPositiveXTransitionPreset 32 .rodata
// linker-alias: gPartyMenuBankedListTransitionPreset gPartyMenuPositiveXTransitionPreset 48 .rodata
// linker-alias: gPartyMenuBankedPanelPositiveYTransitionPreset gPartyMenuPositiveXTransitionPreset 64 .rodata
const PartyMenuWindowTransitionPreset gPartyMenuPositiveXTransitionPreset[5] = {
    {{
        { 4, 128, 0, 0, 0 },
        { 4, 128, 0, 0, 0 },
    }},
    {{
        { 6, -64, 0, 0, 0 },
        { 6, -64, 0, 0, 0 },
    }},
    {{
        { 15, 0, -32, 0, 0 },
        { 6, 0, -32, 0, 0 },
    }},
    {{
        { 10, 0, 192, 0, 0 },
        { 15, 0, 192, 0, 0 },
    }},
    {{
        { 15, 0, 96, 0, 0 },
        { 6, 0, 96, 0, 0 },
    }},
};
