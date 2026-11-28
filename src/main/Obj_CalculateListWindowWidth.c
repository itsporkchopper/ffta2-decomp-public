#include "types.h"
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_loop_invariants off
typedef struct {
    u8 rowCount;
    u8 pad1[3];
    u8 *primaryTextInputs[0x80];
    u8 *secondaryTextOrValues[0x80];
    u8 pad2[0x50c - 0x404];
    u8 formatSecondaryValues : 1;
} ListWidthRowInputsPrefixView;
typedef struct {
    u8 pad0[0x14];
    u16 windowWidthPixels;
    u8 pad16[0x678 - 0x16];
    s32 widthCalculationMode;
    s32 listLayoutMode;
    u8 pad680[0x68d - 0x680];
    u8 visibleChoiceRowCount;
} ListWidthWindowPrefixView;
typedef struct {
    u8 pad0[0x18];
    u16 configuredWidthPixels;
    u8 pad1a[0x2c - 0x1a];
    s32 secondaryTextAlignmentMode;
    u8 columnGapPixels;
    u8 rightPaddingPixels;
    u8 pad32[2];
    u8 *extraTextString;
    u8 minimumWindowWidthPixels;
} ListWidthConfigurationPrefixView;

extern u8 Text_GetLineWidth(u8 *encodedText, s32 z);
extern u8 Text_GetFormattedValueWidth(u8 *valueCarrier);

void Obj_CalculateListWindowWidth(ListWidthWindowPrefixView *listWindow, ListWidthConfigurationPrefixView *widthConfiguration, ListWidthRowInputsPrefixView *rowInputs, s32 minimumWidthPixels)
{
    ListWidthRowInputsPrefixView *rowData = rowInputs;
    ListWidthConfigurationPrefixView *configuration = widthConfiguration;
    ListWidthWindowPrefixView *window = listWindow;
    s32 rowIndex;
    u8 rowWidthPixels;
    u32 maximumContentWidthPixels;
    u32 z;
    s32 minimumWidthBound = minimumWidthPixels;
    u8 layoutExtraWidthPixels;
    u32 candidateWidthPixels;
    switch (window->widthCalculationMode) {
    case 0:
    case 2: {
        u16 configuredWidthPixels = configuration->configuredWidthPixels;
        window->windowWidthPixels = configuredWidthPixels;
        if (minimumWidthBound > configuredWidthPixels) window->windowWidthPixels = minimumWidthBound;
        return;
    }
    case 1:
    case 3:
        maximumContentWidthPixels = configuration->configuredWidthPixels;
        layoutExtraWidthPixels = 0;
        if (window->listLayoutMode == 2) layoutExtraWidthPixels = 6;
        rowIndex = 0;
        z = rowIndex;
        goto c1;
    b1:
        rowWidthPixels = Text_GetLineWidth(rowData->primaryTextInputs[rowIndex], z);
        if (rowData->secondaryTextOrValues[rowIndex] != 0 && configuration->secondaryTextAlignmentMode == 2) {
            if (rowData->formatSecondaryValues == 1) rowWidthPixels += Text_GetFormattedValueWidth(rowData->secondaryTextOrValues[rowIndex]);
            else rowWidthPixels += Text_GetLineWidth(rowData->secondaryTextOrValues[rowIndex], 0);
            rowWidthPixels += configuration->columnGapPixels + configuration->rightPaddingPixels;
        }
        if ((s32)rowWidthPixels > (s32)maximumContentWidthPixels) maximumContentWidthPixels = rowWidthPixels;
        rowIndex++;
    c1:
        if (rowIndex < rowData->rowCount) goto b1;
        if (configuration->secondaryTextAlignmentMode == 1) {
            z = 0;
            rowIndex = z;
            goto c2;
        b2:
            if (rowData->secondaryTextOrValues[rowIndex] != 0) {
                if (rowData->formatSecondaryValues == 1) rowWidthPixels = Text_GetFormattedValueWidth(rowData->secondaryTextOrValues[rowIndex]);
                else rowWidthPixels = Text_GetLineWidth(rowData->secondaryTextOrValues[rowIndex], 0);
                rowWidthPixels += configuration->columnGapPixels + configuration->rightPaddingPixels;
                candidateWidthPixels = rowWidthPixels;
                if (z < candidateWidthPixels) z = candidateWidthPixels;
            }
            rowIndex++;
        c2:
            if (rowIndex < rowData->rowCount) goto b2;
            maximumContentWidthPixels = (u16)(maximumContentWidthPixels + z);
        }
        if (window->visibleChoiceRowCount < rowData->rowCount) {
            window->windowWidthPixels = maximumContentWidthPixels + 0x22 + layoutExtraWidthPixels;
            if (window->listLayoutMode == 2) {
                candidateWidthPixels = Text_GetLineWidth(configuration->extraTextString, 0);
                if ((s32)(candidateWidthPixels + 0x21) > window->windowWidthPixels) window->windowWidthPixels = candidateWidthPixels + 0x21;
            }
        } else {
            window->windowWidthPixels = maximumContentWidthPixels + 0x18 + layoutExtraWidthPixels;
            if (window->listLayoutMode == 2) {
                candidateWidthPixels = Text_GetLineWidth(configuration->extraTextString, 0);
                if ((s32)(candidateWidthPixels + 0x17) > window->windowWidthPixels) window->windowWidthPixels = candidateWidthPixels + 0x17;
            }
        }
        if (configuration->minimumWindowWidthPixels > window->windowWidthPixels) window->windowWidthPixels = configuration->minimumWindowWidthPixels;
        if (minimumWidthBound > window->windowWidthPixels) window->windowWidthPixels = minimumWidthBound;
        break;
    }
}
