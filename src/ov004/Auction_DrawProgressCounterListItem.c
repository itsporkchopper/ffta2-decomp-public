#include "auction_state.h"
#include "ui_element.h"
#pragma opt_lifetimes off
#pragma opt_propagation off

typedef struct {
    u8 pad[0x95c];
    u8 *f95c;
} Ctx;

#include "save_data.h"

extern AuctionControl gAuction;
extern void *UiElement_FindById(void *, s32);
extern void UiText_SetMessage(void *, u16, s32);
extern SaveAuctionState *Auction_GetSavedState(void);
extern void UiNumber_SetValue(void *, s32, s32);
extern s32 _s32_div_f(s32, s32);
extern void UiImage_SetTextureRectIndex(void *, u8);

s32 Auction_DrawProgressCounterListItem(void *unused, void *rowElements, s32 unused2, s32 counterIndex)
{
    u32 counterValue;
    u16 *progressCounters;
    s32 gaugeWidth;
    s32 limitReached;
    UiElement *counterNameElement;
    UiElement *i11;
    u8 *counterLimitRows = *(u8 **)((u8 *)gAuction.runtime + 0x95c);
    UiElement *limitReachedElement;

    counterNameElement = UiElement_FindById(rowElements, 0);
    UiText_SetMessage(counterNameElement, (u16)((u32)counterIndex + 0x1bd8), 0);
    counterNameElement->visible = *(u32 *)((u8 *)gAuction.runtime + 0x8ef0) & 1;
    counterValue = 0;
    progressCounters = Auction_GetSavedState()->progressCounters;
    switch (counterIndex) {
    case 0: counterValue = progressCounters[0]; break;
    case 1: counterValue = progressCounters[1]; break;
    case 2: counterValue = progressCounters[2]; break;
    case 3: counterValue = progressCounters[3]; break;
    case 4: counterValue = progressCounters[4]; break;
    case 5: counterValue = progressCounters[5]; break;
    case 6: counterValue = progressCounters[6]; break;
    case 7: counterValue = progressCounters[7]; break;
    case 8: counterValue = progressCounters[8]; break;
    case 9: counterValue = progressCounters[9]; break;
    }
    UiNumber_SetValue(UiElement_FindById(rowElements, 1), 0, counterValue);
    i11 = UiElement_FindById(rowElements, 0xb);
    gaugeWidth = i11->descriptor->width;
    if ((s32)counterValue >= counterLimitRows[counterIndex * 4]) {
        limitReached = 1;
    } else {
        gaugeWidth = _s32_div_f(gaugeWidth * counterValue, counterLimitRows[counterIndex * 4]);
        limitReached = 0;
    }
    i11->width = gaugeWidth;
    i11->flagsWord |= UI_ELEMENT_FLAG_IMAGE_WIDTH_OVERRIDE;
    limitReachedElement = UiElement_FindById(rowElements, 0xd);
    limitReachedElement->visible = limitReached;
    i11 = UiElement_FindById(rowElements, 0x10);
    {
        s8 *animationStages = gAuction.runtime->counterAnimationStages;
        s8 animationStage = animationStages[counterIndex];
        s32 indicatorVisible;
        if (animationStage == 0 || animationStage > 6) {
            indicatorVisible = 0;
        } else {
            indicatorVisible = 1;
        }
        i11->visible = indicatorVisible;
        if (indicatorVisible) {
            UiImage_SetTextureRectIndex(i11, *(s8 *)((u8 *)gAuction.runtime + counterIndex + 0xd6e) + 0x32);
        }
    }
    return 1;
}
