#include "types.h"

typedef struct {
    u8 pad0[4];
    u8 projectionInstance[0x58 - 4];
    void *animation;
    u8 pad5c[0x70 - 0x5c];
} MenuUnitStagingEntryAccess;

typedef struct {
    u8 pad0[8];
    MenuUnitStagingEntryAccess *entries;
    u8 pad0c[0x145 - 0xc];
    u8 pad145[3];
    s8 tintCounter;
} MenuUnitTransferContextAccess;

extern MenuUnitTransferContextAccess gMenuUnitListRuntimeHeader;
extern void SpriteInstance_InitForProjection(void *);
extern void SpriteAnim_AttachInstance(void *, void *);
extern void MenuUnitSprite_UpdateWorldPositionFromTile(void *);

void MenuUnitSprite_TransferStagedAnimation(MenuUnitStagingEntryAccess *self) {
    MenuUnitTransferContextAccess *runtimeAccess = &gMenuUnitListRuntimeHeader;
    MenuUnitStagingEntryAccess *stagingEntry = &runtimeAccess->entries[((s8 *)runtimeAccess)[0x145] + 1];
    void *animation = stagingEntry->animation;
    if (animation == 0) return;
    if (self->animation != 0) return;
    self->animation = animation;
    SpriteInstance_InitForProjection(self->projectionInstance);
    SpriteAnim_AttachInstance(self->animation, self->projectionInstance);
    MenuUnitSprite_UpdateWorldPositionFromTile(self);
    runtimeAccess->tintCounter = 0x1f;
    stagingEntry->animation = 0;
}
