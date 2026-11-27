#include "types.h"

typedef struct N { u32 f0; struct N *next; u32 f8; u32 key; } N;
extern struct { u32 pad[2]; N *head; } gMenuGraphicsIconAnimationIndexStorage;
extern s32 UiTexture_FindByName(void *p);
extern void MenuGraphics_CreateKeyedVisualTask(u32 a, u32 b, u32 c, u32 d);
extern void MenuGraphics_RequestKeyedVisualRemoval(void *n);
extern u8 gMenuGraphicsPairedKeyVisualAvailabilityTextureKeyStorage;

u32 MenuGraphics_CreatePairedKeyVisualTask(u32 a, u32 b, u32 c)
{
    N *n;
    u32 k = b | (a << 16);
    if (UiTexture_FindByName(&gMenuGraphicsPairedKeyVisualAvailabilityTextureKeyStorage) == 0) return 0;
    n = gMenuGraphicsIconAnimationIndexStorage.head;
    goto cond;
body:
    if (n->key == k) {
        MenuGraphics_RequestKeyedVisualRemoval(n);
        goto done;
    }
    n = n->next;
cond:
    if (n != 0) goto body;
done:
    MenuGraphics_CreateKeyedVisualTask(0, a, b, c);
    return k;
}
