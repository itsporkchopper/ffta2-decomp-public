#include "types.h"

typedef struct { u8 minimumKeyboardRow; u8 maximumKeyboardRow; u8 preferredKeyboardRow; } NameEntryActionFocusKeyboardRowMapRecord;
typedef struct { NameEntryActionFocusKeyboardRowMapRecord actionRowMappings[2]; } NameEntryActionFocusKeyboardRowMapStorage;
typedef struct { u8 keyboardColumns[3]; } NameEntryLayoutFocusKeyboardColumnMapStorage;
typedef struct { u8 keyboardColumns[16]; } NameEntryTextSlotKeyboardColumnMapStorage;

typedef struct {
    u8 pad[0x86];
    u8 keyboardLayout;
    u8 pad2[0x90 - 0x87];
    u8 rememberedFocusGroup;
    u8 pad3[3];
    u16 f94;
    u16 f96;
    u8 pad4[0x1e4 - 0x98];
    void *keyboard;
    u32 pad5[3];
    void *textSlots;
} NameEntryFocusNavigationWindowPrefixView;

extern u8 gNameEntryFirstActionVisualVariantCount[];
extern NameEntryTextSlotKeyboardColumnMapStorage gNameEntryTextSlotFocusKeyboardColumns;
extern void NameEntry_GetKeyboardGridDimensions(void *, s32 *, s32 *);
extern s32 NameEntry_GetTextCursorIndex(void *);
extern void NameEntry_SetInputFocus(NameEntryFocusNavigationWindowPrefixView *, u32, s32);
extern void Sound_PlayMenuEffect(u32);

#pragma opt_strength_reduction off
u32 NameEntry_NavigateInputFocus(NameEntryFocusNavigationWindowPrefixView *window, u32 destinationGroup, u32 sourceGroup, u32 direction, s32 sourceFocus)
{
    NameEntryTextSlotKeyboardColumnMapStorage textSlotKeyboardColumnMap;
    s32 rowCount, columnCount;
    NameEntryActionFocusKeyboardRowMapStorage actionKeyboardRowMap;
    NameEntryLayoutFocusKeyboardColumnMapStorage layoutKeyboardColumnMap;
    s32 destinationFocus, keyboardRow, keyboardColumn;
    u8 *pa, *pb;

    actionKeyboardRowMap = *(NameEntryActionFocusKeyboardRowMapStorage *)(gNameEntryFirstActionVisualVariantCount + 0xd0);
    layoutKeyboardColumnMap = *(NameEntryLayoutFocusKeyboardColumnMapStorage *)(gNameEntryFirstActionVisualVariantCount + 0xd6);
    textSlotKeyboardColumnMap = gNameEntryTextSlotFocusKeyboardColumns;
    if (destinationGroup == sourceGroup) return 0;
    NameEntry_GetKeyboardGridDimensions(window->keyboard, &rowCount, &columnCount);
    switch (destinationGroup) {
    case 0:
        if (sourceGroup == 2) {
            if (sourceFocus < 0 || sourceFocus >= 2) return 0;
            if (window->rememberedFocusGroup == 0) {
                keyboardRow = window->f94;
                window->rememberedFocusGroup = 5;
            } else {
                keyboardRow = actionKeyboardRowMap.actionRowMappings[sourceFocus].preferredKeyboardRow;
                if (keyboardRow >= rowCount) keyboardRow = rowCount - 1;
            }
            switch (direction) {
            case 2:
                keyboardColumn = columnCount - 1;
                break;
            case 3:
                keyboardColumn = 0;
                break;
            default:
                return 0;
            }
        } else if (sourceGroup == 1) {
            if (sourceFocus < 0 || sourceFocus >= 3) return 0;
            if (window->rememberedFocusGroup == 0) {
                keyboardColumn = window->f96;
                window->rememberedFocusGroup = 5;
            } else {
                keyboardColumn = layoutKeyboardColumnMap.keyboardColumns[sourceFocus];
                if (keyboardColumn >= columnCount) keyboardColumn = columnCount - 1;
            }
            switch (direction) {
            case 0:
                keyboardRow = rowCount - 1;
                break;
            case 1:
                keyboardRow = 0;
                break;
            default:
                return 0;
            }
        } else if (sourceGroup == 3) {
            if (window->rememberedFocusGroup == 0) {
                keyboardColumn = window->f96;
                window->rememberedFocusGroup = 5;
            } else {
                keyboardColumn = textSlotKeyboardColumnMap.keyboardColumns[sourceFocus];
                if (keyboardColumn >= columnCount) keyboardColumn = columnCount - 1;
            }
            switch (direction) {
            case 0:
                keyboardRow = rowCount - 1;
                break;
            case 1:
                keyboardRow = 0;
                break;
            default:
                return 0;
            }
        }
        destinationFocus = keyboardRow | (keyboardColumn << 16);
        break;
    case 1:
        destinationFocus = window->keyboardLayout;
        switch (sourceGroup) {
        case 0:
            window->f94 = sourceFocus;
            window->f96 = sourceFocus >> 16;
            window->rememberedFocusGroup = sourceGroup;
            break;
        case 2:
            *(s32 *)&window->f94 = sourceFocus;
            window->rememberedFocusGroup = sourceGroup;
            break;
        }
        break;
    case 2:
        switch (sourceGroup) {
        case 0:
            keyboardRow = (u16)sourceFocus;
            keyboardColumn = (u16)(sourceFocus >> 16);
            destinationFocus = -1;
            sourceFocus = 0;
            goto cond;
        body:
            if (keyboardRow >= actionKeyboardRowMap.actionRowMappings[sourceFocus].minimumKeyboardRow && keyboardRow <= ((NameEntryActionFocusKeyboardRowMapRecord *)&actionKeyboardRowMap.actionRowMappings[0].maximumKeyboardRow)[sourceFocus].minimumKeyboardRow) {
                destinationFocus = sourceFocus;
                goto done;
            }
            sourceFocus++;
        cond:
            if (sourceFocus < 2) goto body;
        done:
            if (destinationFocus == -1) return 0;
            window->rememberedFocusGroup = 0;
            window->f94 = keyboardRow & 0xff;
            window->f96 = keyboardColumn & 0xff;
            break;
        case 1:
        case 3:
            switch (direction) {
            case 0:
                destinationFocus = 1;
                break;
            case 1:
                destinationFocus = 0;
                break;
            case 2:
            case 3:
                return 0;
            }
            window->rememberedFocusGroup = 5;
            break;
        }
        break;
    case 3:
        destinationFocus = NameEntry_GetTextCursorIndex(window->textSlots);
        switch (sourceGroup) {
        case 0:
            window->f94 = sourceFocus;
            window->f96 = sourceFocus >> 16;
            window->rememberedFocusGroup = sourceGroup;
            break;
        case 2:
            *(s32 *)&window->f94 = sourceFocus;
            window->rememberedFocusGroup = sourceGroup;
            break;
        }
        break;
    default:
        return 0;
    }
    NameEntry_SetInputFocus(window, destinationGroup, destinationFocus);
    Sound_PlayMenuEffect(8);
    return 1;
}
#pragma opt_strength_reduction reset
