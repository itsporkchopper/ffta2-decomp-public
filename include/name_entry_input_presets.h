#ifndef FFTA2_NAME_ENTRY_INPUT_PRESETS_H
#define FFTA2_NAME_ENTRY_INPUT_PRESETS_H

#include "name_entry.h"
#include "ui_transition_preset.h"

typedef struct {
    u16 elementIds[4];
} NameEntryActionVisualPreset;

typedef struct {
    u8 visualVariantCount;
    u8 reserved01;
    u16 hiddenElementId;
    NameEntryActionVisualPreset visualVariants[2];
} NameEntryActionPreset;

typedef struct {
    u8 variantLimit;
    u8 reserved01;
    u16 variantMessageBases[2];
    u16 hiddenElementId;
    u16 selectedElementIds[2];
    u16 unselectedElementIds[2];
} NameEntryKeyboardLayoutPreset;

typedef struct {
    u8 minimumKeyboardRow;
    u8 maximumKeyboardRow;
    u8 preferredKeyboardRow;
} NameEntryActionFocusKeyboardRowMapRecord;

typedef struct {
    NameEntryActionFocusKeyboardRowMapRecord actionRowMappings[NAME_ENTRY_ACTION_COUNT];
} NameEntryActionFocusKeyboardRowMapStorage;

typedef struct {
    u8 keyboardColumns[NAME_ENTRY_LAYOUT_COUNT];
} NameEntryLayoutFocusKeyboardColumnMapStorage;

typedef struct {
    u8 keyboardColumns[16];
} NameEntryTextSlotKeyboardColumnMapStorage;

typedef struct {
    NameEntryActionPreset actions[NAME_ENTRY_ACTION_COUNT];
    NameEntryKeyboardLayoutPreset keyboardLayouts[NAME_ENTRY_LAYOUT_COUNT];
    UiTransitionPreset layout0Transitions;
    u16 modeTextMessageIds[2];
    u16 modeTextElementIds[2];
    UiTransitionPreset modeTextTransitions;
    UiTransitionPreset keyboardTransitions;
    UiTransitionPreset layout10Transitions;
    UiTransitionPreset layoutSelectorTransitions;
    UiTransitionPreset actionTransitions;
    UiTransitionPreset textSlotTransitions;
    NameEntryActionFocusKeyboardRowMapStorage actionKeyboardRows;
    NameEntryLayoutFocusKeyboardColumnMapStorage layoutKeyboardColumns;
    NameEntryTextSlotKeyboardColumnMapStorage textSlotKeyboardColumns;
    u8 reservedTail[3];
} NameEntryInputPresetStorage;

SYSTEM_DATA_ASSERT_SIZE(NameEntryActionPreset, 0x14);
SYSTEM_DATA_ASSERT_SIZE(NameEntryKeyboardLayoutPreset, 0x10);
SYSTEM_DATA_ASSERT_SIZE(NameEntryInputPresetStorage, 0xec);

extern NameEntryActionPreset gNameEntryFirstActionVisualVariantCount[NAME_ENTRY_ACTION_COUNT];
extern const NameEntryKeyboardLayoutPreset gNameEntryFirstKeyboardLayoutVariantLimit[NAME_ENTRY_LAYOUT_COUNT];
extern const NameEntryTextSlotKeyboardColumnMapStorage gNameEntryTextSlotFocusKeyboardColumns;

extern const UiTransitionPreset gNameEntryLayout0WindowTransitionPreset;
extern const UiTransitionPreset gNameEntryModeMessageTransitions;
extern const UiTransitionPreset gNameEntryKeyboardTransitions;
extern const UiTransitionPreset gNameEntryLayout10WindowTransitionPreset;
extern const UiTransitionPreset gNameEntryLayoutSelectorTransitions;
extern const UiTransitionPreset gNameEntryActionTransitions;
extern const UiTransitionPreset gNameEntryTextSlotsTransitionPreset;

#endif
