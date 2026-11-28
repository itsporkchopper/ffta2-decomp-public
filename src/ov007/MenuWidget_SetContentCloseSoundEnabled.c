#include "types.h"

typedef struct {
    u8 pad[0x2ec];
    u32 a : 3;
    u32 closeSoundSuppressed : 1;
} MenuWidgetContentCloseSoundControlPrefixView;

void MenuWidget_SetContentCloseSoundEnabled(MenuWidgetContentCloseSoundControlPrefixView *contentLists, int closeSoundEnabled)
{
    if (contentLists == 0) {
        return;
    }
    contentLists->closeSoundSuppressed = (closeSoundEnabled == 0);
}
