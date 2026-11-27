#include "types.h"

typedef struct { u8 pad[0x7c]; u8 *f7c; } W;
typedef struct { u8 pad[0x9c]; W *listWindow; } NameEntryKeyboardListAccess;
typedef struct { u8 pad[0x1e4]; NameEntryKeyboardListAccess *keyboard; u32 pad2; void *b; void *actions; void *d; } NameEntryVariantChildrenAccess;

extern void NameEntry_SetKeyboardGridVariant(NameEntryKeyboardListAccess *);
extern void UiElements_ClearTextUploadMarks(void *);
extern void NameEntry_SetActionVisualVariant(void *, u32);
extern void Sound_PlayMenuEffect(u32);

void NameEntry_SetKeyboardVariant(NameEntryVariantChildrenAccess *window, u8 variant)
{
    u8 *p;
    if (*((u8 *)window + 0x87) == (u8)variant) return;
    if (window->keyboard != 0) {
        NameEntry_SetKeyboardGridVariant(window->keyboard);
        if (window->keyboard->listWindow != 0 && (p = window->keyboard->listWindow->f7c) != 0) {
            UiElements_ClearTextUploadMarks(p + 0x24);
        }
    }
    if (window->actions != 0) {
        NameEntry_SetActionVisualVariant(window->actions, variant);
    }
    Sound_PlayMenuEffect(1);
    *((u8 *)window + 0x87) = variant;
}
