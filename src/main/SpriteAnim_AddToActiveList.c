#include "types.h"

extern void *List_Prepend(void *listHead);

typedef struct {
    u8 pad[0x5fa4];
    void *activeAnimations;
} SpriteAnimActiveListManagerPrefixView;

void SpriteAnim_AddToActiveList(SpriteAnimActiveListManagerPrefixView *manager)
{
    manager->activeAnimations = List_Prepend(manager->activeAnimations);
}
