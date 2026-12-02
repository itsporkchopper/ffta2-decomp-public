#include "menu_widget_timed_message_preset.h"
typedef struct {
    u8 pad0[0x7c];
    u8 state;
    u8 pad7d[7];
    u8 presetIndex;
    u8 advanceReasonCode;
    u16 elapsedUpdateCount;
    u8 pageIndex;
    u8 pageCount;
    MenuWidgetTimedMessagePageCondition pageConditions[2];
} MenuWidgetTimedMessageHostView;
#pragma opt_strength_reduction off
void MenuWidget_SetTimedMessageHostPreset(MenuWidgetTimedMessageHostView *host, s32 presetIndex)
{
    s32 pageIndex;
    const MenuWidgetTimedMessagePreset *preset;
    const MenuWidgetTimedMessagePageCondition *presetPage;
    MenuWidgetTimedMessagePageCondition *hostPage;
    if (host->state != 0) return;
    preset = &gMenuWidgetTimedMessageHostPresets.hostPresets[presetIndex];
    host->presetIndex = presetIndex;
    host->pageCount = preset->pageCount;
    pageIndex = 0;
    goto cond;
body:
    presetPage = &preset->pageConditions[pageIndex];
    hostPage = &host->pageConditions[pageIndex];
    hostPage->messageId = presetPage->messageId;
    pageIndex++;
    hostPage->timeoutUpdateCount = presetPage->timeoutUpdateCount;
    hostPage->inputDelayUpdateCount = presetPage->inputDelayUpdateCount;
    hostPage->advanceButtonMask = presetPage->advanceButtonMask;
cond:
    if (pageIndex < host->pageCount) goto body;
    host->advanceReasonCode = 0;
    host->elapsedUpdateCount = 0;
    host->pageIndex = 0;
}
