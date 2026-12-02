#include "ui_object.h"

typedef struct {
    UiObj *entryTitleSequenceWindow;
    UiObj *childRequestSequenceWindow;
    UiObj *unitSummaryWindow;
    UiObj *savedCounterAdjustmentWindow;
    UiObj *fiveChoiceWindow;
    UiObj *textPanelGroup;
    UiObj *fixedPointValueWindow;
    UiObj *alternatingTextRequestHost;
    UiObj *percentValueWindow;
    UiObj *sharedTextureHost;
    UiObj *numberPairWindow;
    UiObj *gameOverSequenceWindow;
    UiObj *battleClearSequenceWindow;
    UiObj *timedBattleStartSequenceWindow;
    UiObj *messageIndexSelectionWindow;
    UiObj *battleStartTextSequenceWindow;
    UiObj *battleStartBannerSequenceWindow;
} UiWindowRegistryState;

SYSTEM_DATA_ASSERT_SIZE(UiWindowRegistryState, 0x44);

UiWindowRegistryState gUiWindows;
