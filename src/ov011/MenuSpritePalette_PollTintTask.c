#include "types.h"

typedef struct {
    u8 pad0[0x6c];
    void *selectedEntryRecord;
    u8 pad70[0x61c - 0x70];
    u32 auxiliaryTask;
} MenuSpritePaletteTintTaskContextPrefixView;

extern MenuSpritePaletteTintTaskContextPrefixView *gPartyMenu;
extern s32 MenuSpritePalette_PollTint(void *);
extern void Task_Kill(void *);

void MenuSpritePalette_PollTintTask(void *task) {
    MenuSpritePaletteTintTaskContextPrefixView *context = gPartyMenu;
    if (MenuSpritePalette_PollTint(context->selectedEntryRecord) == 0) return;
    Task_Kill(task);
    context->auxiliaryTask = 0;
}
