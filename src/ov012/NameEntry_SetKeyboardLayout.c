#include "types.h"
#pragma opt_propagation off

typedef struct { u8 pad[0x7c]; u8 *f7c; } W;
typedef struct { u8 pad[0x9c]; W *listWindow; } NameEntryKeyboardListAccess;
typedef struct { u8 pad[0x1e4]; NameEntryKeyboardListAccess *keyboard; u32 pad2; void *layoutSelector; void *c; void *d; } NameEntryLayoutChildrenAccess;
typedef struct { u8 variantLimit; u8 pad[15]; } E;

extern const E gNameEntryFirstKeyboardLayoutVariantLimit[];
extern void NameEntry_SetKeyboardGridLayout(NameEntryKeyboardListAccess *, u32);
extern void UiElements_ClearTextUploadMarks(void *);
extern void NameEntry_SetLayoutSelectorSelection(void *, u32);
extern void NameEntry_SetKeyboardVariant(NameEntryLayoutChildrenAccess *, u8);
extern void Sound_PlayMenuEffect(u32);

void NameEntry_SetKeyboardLayout(NameEntryLayoutChildrenAccess *window, u8 layout)
{
    NameEntryLayoutChildrenAccess *windowState = window;
    u8 *p;
    u8 variantLimit;
    if (*((u8 *)windowState + 0x86) == layout) return;
    Sound_PlayMenuEffect(9);
    if (windowState->keyboard != 0) {
        NameEntry_SetKeyboardGridLayout(windowState->keyboard, layout);
        if (windowState->keyboard->listWindow != 0 && (p = windowState->keyboard->listWindow->f7c) != 0) {
            UiElements_ClearTextUploadMarks(p + 0x24);
        }
    }
    if (windowState->layoutSelector != 0) {
        NameEntry_SetLayoutSelectorSelection(windowState->layoutSelector, layout);
    }
    *((u8 *)windowState + 0x86) = layout;
    variantLimit = (*((u8 *)windowState + 0x86) >= 3) ? 0 : gNameEntryFirstKeyboardLayoutVariantLimit[*((u8 *)windowState + 0x86)].variantLimit;
    if (*((u8 *)windowState + 0x87) >= (u8)variantLimit) {
        NameEntry_SetKeyboardVariant(windowState, 0);
    }
}
