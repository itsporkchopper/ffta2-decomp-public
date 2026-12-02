#include "types.h"

extern char gUiWindowBattleStartBannerDisplayEntriesPathFormatStorage[];
extern char gUiWindowBattleStartBannerDisplayNodesPathFormatStorage[];
extern char gUiWindowBattleStartTextDisplayEntriesPathFormatStorage[];
extern char gUiWindowBattleStartTextDisplayNodesPathFormatStorage[];
extern char gUiWindowEntryTitleDisplayEntriesPathFormatStorage[];
extern char gUiWindowEntryTitleDisplayNodesPathFormatStorage[];
extern char gUiWindowTimedBattleStartDisplayEntriesPathFormatStorage[];
extern char gUiWindowTimedBattleStartDisplayNodesPathFormatStorage[];

typedef struct {
    s32 sharedTextAllocation;
    s32 fiveChoiceIndex;
    const char *displayPathFormats[4][2];
} UiWindowSequencePathState;

UiWindowSequencePathState gUiWindowSharedTextChoiceAndSequenceStorage = {
    -1,
    -1,
    {
        { gUiWindowEntryTitleDisplayNodesPathFormatStorage, gUiWindowEntryTitleDisplayEntriesPathFormatStorage },
        { gUiWindowBattleStartBannerDisplayNodesPathFormatStorage, gUiWindowBattleStartBannerDisplayEntriesPathFormatStorage },
        { gUiWindowBattleStartTextDisplayNodesPathFormatStorage, gUiWindowBattleStartTextDisplayEntriesPathFormatStorage },
        { gUiWindowTimedBattleStartDisplayNodesPathFormatStorage, gUiWindowTimedBattleStartDisplayEntriesPathFormatStorage },
    },
};
