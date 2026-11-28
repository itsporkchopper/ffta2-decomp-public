#include "types.h"

extern void SpriteAnim_QueueAllTextureUploads(void *manager);
extern void SpriteAnim_InvalidatePaletteUploads(void *animation);

typedef struct SpriteAnimGraphicsUploadListLink {
    struct SpriteAnimGraphicsUploadListLink *next;
} SpriteAnimGraphicsUploadListLink;

typedef struct {
    u8 pad[0x5fa4];
    SpriteAnimGraphicsUploadListLink *activeAnimations;
} SpriteAnimGraphicsUploadManagerPrefixView;

void SpriteAnim_RequestAllGraphicsUploads(SpriteAnimGraphicsUploadManagerPrefixView *manager)
{
    SpriteAnimGraphicsUploadListLink *animation;
    SpriteAnim_QueueAllTextureUploads(manager);
    animation = manager->activeAnimations;
    goto c;
b:
    SpriteAnim_InvalidatePaletteUploads(animation);
    animation = animation->next;
c:
    if (animation != 0) goto b;
}
