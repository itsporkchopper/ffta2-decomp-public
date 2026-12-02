#ifndef MENU_WIDGET_TIMED_MESSAGE_PRESET_H
#define MENU_WIDGET_TIMED_MESSAGE_PRESET_H

#include "types.h"

typedef struct {
    u16 messageId;
    u16 timeoutUpdateCount;
    u16 inputDelayUpdateCount;
    u16 advanceButtonMask;
} MenuWidgetTimedMessagePageCondition;

typedef struct {
    u8 pageCount;
    u8 reserved;
    MenuWidgetTimedMessagePageCondition pageConditions[2];
} MenuWidgetTimedMessagePreset;

typedef struct {
    MenuWidgetTimedMessagePreset hostPresets[21];
    u8 resultCodes[2][21];
} MenuWidgetTimedMessageTables;

extern const MenuWidgetTimedMessageTables gMenuWidgetTimedMessageHostPresets;
extern const u8 gMenuWidgetTimedMessageResultCodes[2][21];

#endif
