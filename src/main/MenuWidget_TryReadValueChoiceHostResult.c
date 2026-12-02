#include "menu_widget_flow.h"

typedef struct {
    MenuWidgetObject widget;
    u8 resultCode;
    u8 pad3[3];
    MenuWidgetGridContentChoiceList *choiceData;
    s32 choiceRequest;
} MenuWidgetValueChoiceHostView;

extern s32 UiWindow_GetRequestChoiceIndex(s32);

s32 MenuWidget_TryReadValueChoiceHostResult(MenuWidgetValueChoiceHostView *host, u8 *resultOut)
{
    if (host->widget.kind != 1) return 0;
    if (host->resultCode != 0) {
        if (resultOut != 0) {
            s32 choiceIndex = UiWindow_GetRequestChoiceIndex(host->choiceRequest);
            resultOut[0] = host->resultCode;
            resultOut[1] = host->choiceData->choices[choiceIndex].choiceTypeCode;
        }
        return 1;
    }
    return 0;
}
