#include "types.h"

// linker-alias: gMenuWidgetGridContentFlowSelectorByChoiceTypeUnreferencedStorage gMenuWidgetGridContentFlowSelectorByChoiceType 0x7 .rodata

typedef struct {
    u8 selectorByChoiceType[7];
    u8 unreferencedStorage;
} MenuWidgetGridContentFlowSelectors;

const MenuWidgetGridContentFlowSelectors gMenuWidgetGridContentFlowSelectorByChoiceType = {
    { 0, 3, 4, 0, 1, 2, 2 }, 0,
};
