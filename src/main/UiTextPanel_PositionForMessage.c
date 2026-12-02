#include "types.h"

typedef struct UiTextPanelGroupOffsetPrefixView {
    u8 pad0[0x7c];
    s16 groupZeroOffsetX;
    s16 groupZeroOffsetY;
    s16 groupOneOffsetX;
    s16 groupOneOffsetY;
    s16 groupTwoOffsetX;
    s16 groupTwoOffsetY;
} UiTextPanelGroupOffsetPrefixView;

typedef struct UiTextPanelGroupPointerPrefixView {
    u8 pad[0x14];
    u8 *panelGroup;
} UiTextPanelGroupPointerPrefixView;

typedef struct UiTextPanelPositioningLayoutHeaderView {
    u8 pad0[4];
    s16 originX;
    s16 originY;
    u16 width;
    u16 height;
} UiTextPanelPositioningLayoutHeaderView;

typedef struct UiTextPanelWidthSampleMessageIdsView {
    u16 messageIds[6];
} UiTextPanelWidthSampleMessageIdsView;

typedef struct UiTextPanelPositioningDescriptorPrefixView {
    s16 pad0[4];
    s16 xPosition;
} UiTextPanelPositioningDescriptorPrefixView;

typedef struct UiTextPanelPositionedTextElementPrefixView {
    UiTextPanelPositioningDescriptorPrefixView *descriptor;
    u8 pad4[8];
    s16 xPosition;
    u8 padE[2];
    u16 width;
    u8 pad12[0xe];
    void *encodedTextAddress;
} UiTextPanelPositionedTextElementPrefixView;

typedef struct UiTextPanelPositioningWindowPrefixView {
    u8 pad0[0x1c];
    s16 xPosition;
    s16 yPosition;
    u8 pad20[0x5c];
    u8 f7c;
    u8 pad7d[4];
    u8 verticalSlotIndex;
    u16 messageId;
    u16 layoutId;
    s8 horizontalGroupIndex;
    u8 pad87;
    s32 pad88 : 19;
    s32 f88_19 : 1;
} UiTextPanelPositioningWindowPrefixView;

extern UiTextPanelGroupPointerPrefixView gUiWindows;
extern void *gUiWindowSharedHelpLayoutResource;
extern const u16 gUiWindowUnitFaceTextVariantOneTransitionTail[];

extern UiTextPanelPositioningLayoutHeaderView *UiResource_FindLayoutById(void *layoutResourceAddress, u32 layoutId);
extern void MI_CpuFill8(void *destination, s32 fillValue, s32 byteCount);
extern s32 Msg_GetString(s32 messageId, s32 textAddressOut, s32 out2);
extern void Text_Copy(void *destination, s32 encodedTextAddress);
extern void Text_ConcatFirstSegments(void *destination, void *firstSegmentText, s32 secondSegmentTextAddress);
extern s32 Text_GetLineWidth(void *encodedText, s32 unused);

void UiTextPanel_PositionForMessage(UiTextPanelPositioningWindowPrefixView *window, u8 verticalSlotIndex, UiTextPanelPositionedTextElementPrefixView *textElement)
{
    UiTextPanelPositioningLayoutHeaderView *layoutHeader;
    s32 sampleIndex;
    s32 horizontalInset;
    s32 positioningTextWidth;
    u8 sampleTextBuffer[0x3e];
    UiTextPanelWidthSampleMessageIdsView widthSampleMessageIds;
    s32 sampleTextWidth;
    s32 layoutOriginCoordinate;

    layoutHeader = UiResource_FindLayoutById(gUiWindowSharedHelpLayoutResource, window->layoutId);
    if (window == 0) return;
    if (window->f88_19 == 0) {
        layoutOriginCoordinate = layoutHeader->originX;
        window->xPosition = layoutOriginCoordinate;
        window->xPosition = layoutOriginCoordinate + *(s16 *)(gUiWindows.panelGroup + window->horizontalGroupIndex * 4 + 0x7c);
        window->yPosition = layoutHeader->originY - layoutHeader->height * verticalSlotIndex;
        window->yPosition = window->yPosition + *(s16 *)(gUiWindows.panelGroup + window->horizontalGroupIndex * 4 + 0x7e);
    } else {
        layoutOriginCoordinate = layoutHeader->originX;
        window->xPosition = layoutOriginCoordinate;
        window->xPosition = layoutOriginCoordinate + ((UiTextPanelGroupOffsetPrefixView *)gUiWindows.panelGroup)->groupTwoOffsetX;
        layoutOriginCoordinate = layoutHeader->originY;
        window->yPosition = layoutOriginCoordinate;
        window->yPosition = layoutOriginCoordinate + ((UiTextPanelGroupOffsetPrefixView *)gUiWindows.panelGroup)->groupTwoOffsetY;
    }
    if (window->f88_19 == 0 && textElement->encodedTextAddress != 0) {
        positioningTextWidth = 0;
        if (window->messageId == 0x4274) {
            widthSampleMessageIds = *(UiTextPanelWidthSampleMessageIdsView *)(gUiWindowUnitFaceTextVariantOneTransitionTail + 0x16);
            sampleIndex = 0;
            goto cond;
        body:
            {
                MI_CpuFill8(sampleTextBuffer, 0, 0x3e);
                Text_Copy(sampleTextBuffer, Msg_GetString(0x4274, 0, 0));
                Text_ConcatFirstSegments(sampleTextBuffer, sampleTextBuffer, Msg_GetString(widthSampleMessageIds.messageIds[sampleIndex], 0, 0));
                sampleTextWidth = Text_GetLineWidth(sampleTextBuffer, 0);
                if (positioningTextWidth < sampleTextWidth) positioningTextWidth = sampleTextWidth;
                sampleIndex++;
            }
        cond:
            if (sampleIndex < 6) goto body;
        } else {
            positioningTextWidth = Text_GetLineWidth(textElement->encodedTextAddress, positioningTextWidth);
        }
        if (positioningTextWidth < 0x54) positioningTextWidth = 0x54;
        horizontalInset = textElement->width - 0xc - positioningTextWidth;
        if (horizontalInset < 0) horizontalInset = 0;
        if (window->horizontalGroupIndex == 0) {
            window->xPosition = window->xPosition + horizontalInset;
        } else {
            window->xPosition = window->xPosition - horizontalInset;
            { s32 descriptorRelativeX = layoutHeader->originX; descriptorRelativeX = textElement->descriptor->xPosition - descriptorRelativeX; textElement->xPosition = horizontalInset + (descriptorRelativeX < 0 ? -descriptorRelativeX : descriptorRelativeX); }
        }
    }
    window->verticalSlotIndex = verticalSlotIndex;
}
