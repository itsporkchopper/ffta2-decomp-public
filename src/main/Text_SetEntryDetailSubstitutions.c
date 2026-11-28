#include "types.h"
typedef struct {
    u8 pad0[4];
    s32 detailSubstitutionValue;
    u8 itemEntryCount;
    u8 pad9;
    u16 firstItemId;
    u8 firstItemCount;
    u8 padd;
    u16 secondItemId;
    u8 secondItemCount;
    u8 pad11;
    u8 additionalEntryCount;
    u8 firstAdditionalMessageIndex;
    u8 firstAdditionalValue;
    u8 secondAdditionalMessageIndex;
    u8 secondAdditionalValue;
    u8 thirdAdditionalMessageIndex;
    u8 thirdAdditionalValue;
    u8 fourthAdditionalMessageIndex;
    u8 fourthAdditionalValue;
} EntryDetailSubstitutionInputPrefixView;
extern s32 gTextEntryDetailSubstitutionValue;
extern u16 gTextSubstitutionToken4MessageId;
extern s32 gTextSubstitutionToken5Value;
extern u16 gTextSubstitutionToken6MessageId;
extern s32 gTextSubstitutionToken7Value;
extern u16 gTextSubstitutionToken8MessageId;
extern s32 gTextSubstitutionToken9Value;
extern u16 gTextSubstitutionToken10MessageId;
extern s32 gTextSubstitutionToken11Value;
extern u16 gTextSubstitutionToken41MessageId;
extern s32 gTextSubstitutionToken42Value;
extern u16 gTextSubstitutionToken43MessageId;
extern s32 gTextSubstitutionToken44Value;
extern s32 Inventory_GetOwnedMinusEquippedCount(u32);
void Text_SetEntryDetailSubstitutions(EntryDetailSubstitutionInputPrefixView *details)
{
    s32 itemCount;
    s32 adjustedItemCount;
    if (details->detailSubstitutionValue != -1) gTextEntryDetailSubstitutionValue = details->detailSubstitutionValue;
    if (details->itemEntryCount >= 1) {
        gTextSubstitutionToken4MessageId = details->firstItemId + 0x2af8;
        itemCount = details->firstItemCount;
        adjustedItemCount = itemCount - Inventory_GetOwnedMinusEquippedCount(details->firstItemId);
        if (adjustedItemCount <= 0) adjustedItemCount = itemCount;
        gTextSubstitutionToken5Value = adjustedItemCount;
    }
    if (details->itemEntryCount >= 2) {
        gTextSubstitutionToken6MessageId = details->secondItemId + 0x2af8;
        itemCount = details->secondItemCount;
        adjustedItemCount = itemCount - Inventory_GetOwnedMinusEquippedCount(details->secondItemId);
        if (adjustedItemCount <= 0) adjustedItemCount = itemCount;
        gTextSubstitutionToken7Value = adjustedItemCount;
    }
    if (details->additionalEntryCount >= 1) {
        gTextSubstitutionToken8MessageId = details->firstAdditionalMessageIndex + 0x429b;
        gTextSubstitutionToken9Value = details->firstAdditionalValue;
    }
    if (details->additionalEntryCount >= 2) {
        gTextSubstitutionToken10MessageId = details->secondAdditionalMessageIndex + 0x429b;
        gTextSubstitutionToken11Value = details->secondAdditionalValue;
    }
    if (details->additionalEntryCount >= 3) {
        gTextSubstitutionToken41MessageId = details->thirdAdditionalMessageIndex + 0x429b;
        gTextSubstitutionToken42Value = details->thirdAdditionalValue;
    }
    if (details->additionalEntryCount >= 4) {
        gTextSubstitutionToken43MessageId = details->fourthAdditionalMessageIndex + 0x429b;
        gTextSubstitutionToken44Value = details->fourthAdditionalValue;
    }
}
