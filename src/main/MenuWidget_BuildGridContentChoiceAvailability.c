#include "types.h"

extern u8 gMenuWidgetGridContentChoiceTypeCodesStorage[];

extern s32 MenuWidget_HasEntryMatchingFilter(s32);
extern s32 MenuWidget_IsGridContentChoiceTypeOneAvailable(void);
extern u32 EventScript_GetSavedEventState(void);
extern s32 MenuWidget_HasTextContentMatchingFilter(s32);
extern s32 MenuWidget_HasMessageImageMatchingFilter(s32);
extern s32 ItemSelect_CollectOwnedItemsByCategory(s32, s32, s32);
extern s32 MenuWidget_HasFlagEnabledMessageIndex(void);
extern s32 MenuWidget_CollectFlaggedMessageIndices(s32, s32);

typedef struct {
    u8 choiceCount;
    u8 e[1][2];
} MenuWidgetGridContentChoiceList;
typedef u8 MenuWidgetChoicePair[2];
static inline s32 nz(s32 v)
{
    switch (v) {
    default:
        return 1;
    case 0:
        return 0;
    }
}

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void MenuWidget_BuildGridContentChoiceAvailability(MenuWidgetGridContentChoiceList *choiceList)
{
    MenuWidgetChoicePair *choiceEntries;
    u8 *choiceEntry;
    s32 i;
    u8 choiceTypeCode;
    u32 choiceCount;
    choiceList->choiceCount = 0;
    choiceEntries = (MenuWidgetChoicePair *)((u8 *)choiceList + 1);
    i = 0;
    goto cond;
body:
    choiceCount = choiceList->choiceCount;
    choiceEntry = choiceEntries[choiceCount];
    choiceEntry[0] = 0;
    choiceTypeCode = gMenuWidgetGridContentChoiceTypeCodesStorage[i];
    switch (choiceTypeCode) {
    case 0:
        if (MenuWidget_HasEntryMatchingFilter(0x2100) != 0) {
            choiceEntry[0] = 1;
        }
        break;
    case 1:
        if (MenuWidget_IsGridContentChoiceTypeOneAvailable() != 0) {
            choiceEntry[0] = 1;
        }
        break;
    case 2:
        if (EventScript_GetSavedEventState() >= 0x17c) {
            choiceEntry[0] = 1;
        }
        break;
    case 3:
        if (MenuWidget_HasTextContentMatchingFilter(4) != 0) {
            choiceEntry[0] = 1;
        } else if (MenuWidget_HasMessageImageMatchingFilter(4) != 0) {
            choiceEntry[0] = 1;
        }
        break;
    case 4:
        if (nz(ItemSelect_CollectOwnedItemsByCategory(0xff, 0, 1)) != 0) {
            choiceEntry[0] = 1;
        }
        break;
    case 5:
        if (MenuWidget_HasFlagEnabledMessageIndex() != 0) {
            choiceEntry[0] = 1;
        }
        break;
    case 6:
        if (nz(MenuWidget_CollectFlaggedMessageIndices(0, 1)) != 0) {
            choiceEntry[0] = 1;
        }
        break;
    }
    choiceEntry[1] = choiceTypeCode;
    choiceList->choiceCount++;
    i++;
cond:
    if (i < 7) goto body;
}
