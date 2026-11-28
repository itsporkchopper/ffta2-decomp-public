#include "types.h"

extern void SpriteAnim_QueueTextureUploads(void *animation);

typedef struct SpriteAnimTextureUploadListLink {
    struct SpriteAnimTextureUploadListLink *next;
} SpriteAnimTextureUploadListLink;

typedef struct {
    u8 pad[0x5fa4];
    SpriteAnimTextureUploadListLink *activeAnimations;
} SpriteAnimTextureUploadManagerPrefixView;

u32 SpriteAnim_QueueAllTextureUploads(SpriteAnimTextureUploadManagerPrefixView *manager)
{
    SpriteAnimTextureUploadListLink *animation = manager->activeAnimations;
    goto c;
b:
    SpriteAnim_QueueTextureUploads(animation);
    animation = animation->next;
c:
    if (animation != 0) goto b;
    return 1;
}
