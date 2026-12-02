#ifndef FFTA2_AUCTION_SUB_WINDOW_PRESETS_H
#define FFTA2_AUCTION_SUB_WINDOW_PRESETS_H

#include "ui_transition_preset.h"

typedef struct {
    u16 choiceResultMessageIds[5];
    UiTransitionPreset transitions[5];
    u8 unreferencedTail[6];
} AuctionSubWindowPresetStorage;

typedef char AuctionSubWindowPresetStorageSizeCheck[(sizeof(AuctionSubWindowPresetStorage) == 0x60) ? 1 : -1];

extern const AuctionSubWindowPresetStorage gAuctionSubChoiceResultMessageIds;
extern u16 gAuctionSubChoiceHelpMessageIds[4];
extern const UiTransitionPreset gAuctionSubActionChoiceTransitionStorage;
extern const UiTransitionPreset gAuctionSubItemPreviewTransitionStorage;
extern const UiTransitionPreset gAuctionSubChargeAmountWindowTransitions;
extern const UiTransitionPreset gAuctionSubAvailableBalanceWindowTransitions;
extern const UiTransitionPreset gAuctionSubCounterListTransitionPreset;

#endif
