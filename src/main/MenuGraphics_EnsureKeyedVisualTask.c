#include "types.h"

typedef struct N { u32 f0; struct N *next; u32 f8; u32 key; } N;
extern struct { u32 pad[2]; N *head; } gMenuGraphicsIconAnimationIndexStorage;
extern s32 UiTexture_FindByName(void *p);
extern void MenuGraphics_CreateKeyedVisualTask(u32 a, u32 b, u32 c, u32 d);
extern u8 gMenuGraphicsKeyedVisualAvailabilityTextureKeyStorage;

void MenuGraphics_EnsureKeyedVisualTask(u32 a, u32 b)
{
    N *n;
    if (UiTexture_FindByName(&gMenuGraphicsKeyedVisualAvailabilityTextureKeyStorage) == 0) return;
    n = gMenuGraphicsIconAnimationIndexStorage.head;
    goto cond;
body:
    if (n->key == a) return;
    n = n->next;
cond:
    if (n != 0) goto body;
    MenuGraphics_CreateKeyedVisualTask(a, 0, 0, b);
}
