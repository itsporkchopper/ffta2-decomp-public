#include "types.h"
typedef struct { u8 lo : 1; u8 choiceType : 7; u8 pad1; u16 pad2; u16 choiceValue; } MenuWidgetPackedChoiceEntry;
typedef struct { u16 hdr; MenuWidgetPackedChoiceEntry entries[1]; } MenuWidgetPackedChoiceTable;
typedef struct {
    u8 pad0[0x7c];
    u8 state;
    u8 pad7d[7];
    u8 resultCode;
    u8 pad85[3];
    MenuWidgetPackedChoiceTable *choiceTable;
    void *choiceRequest;
} MenuWidgetPackedChoiceHostView;
typedef struct { u8 resultCode; u8 choiceType; u16 selectedValue; } MenuWidgetPackedChoiceResult;
extern s32 UiWindow_GetRequestChoiceIndex(void *);
s32 MenuWidget_TryReadPackedChoiceHostResult(MenuWidgetPackedChoiceHostView *host, MenuWidgetPackedChoiceResult *out)
{
    if (host->state != 1) return 0;
    if (host->resultCode != 0) {
        if (out != 0) {
            MenuWidgetPackedChoiceEntry *selectedChoice = &host->choiceTable->entries[UiWindow_GetRequestChoiceIndex(host->choiceRequest)];
            out->resultCode = host->resultCode;
            out->choiceType = selectedChoice->choiceType;
            out->selectedValue = selectedChoice->choiceValue;
        }
        return 1;
    }
    return 0;
}
