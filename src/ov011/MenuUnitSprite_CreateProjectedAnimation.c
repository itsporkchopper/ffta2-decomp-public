#include "types.h"

typedef struct {
    u8 pad0[0x144];
    u32 animationFlags;
} MenuUnitAnimationFlagsAccess;

typedef struct {
    void *unit;
    u8 spriteInstanceStorage[0x58 - 4];
    MenuUnitAnimationFlagsAccess *animation;
    u8 pad5c[0x6c - 0x5c];
    u16 animationId;
} MenuUnitSpriteEntryAccess;

typedef struct {
    u8 pad0[0x10];
    void *animationManager;
    u8 pad14[0x140 - 0x14];
    u32 entryNoticeTrigger;
} MenuUnitAnimationContextAccess;

extern MenuUnitAnimationContextAccess gMenuUnitListRuntimeHeader;
extern s32 PartyMenu_GetEntryMode(void);
extern u32 Unit_GetProperty(void *, s32);
extern void SpriteInstance_InitForProjection(void *);
extern u32 Unit_GetDataProperty(void *, s32);
extern MenuUnitAnimationFlagsAccess *SpriteAnim_Create(void *, u32, u32, s32, s32);
extern void SpriteAnim_AddToActiveList(void *, void *);
extern void SpriteAnim_AttachInstance(void *, void *);
extern void SpriteAnim_SetLayerPaletteOffset(void *, s32, u32);
extern void MenuUnitSprite_UpdateWorldPositionFromTile(void *);
extern void SpriteInstance_SetColor(void *, u32);

static inline BOOL fl(void *unit, u32 flagMask) {
    return (Unit_GetProperty(unit, 8) & flagMask) != 0;
}

void MenuUnitSprite_CreateProjectedAnimation(MenuUnitSpriteEntryAccess *self) {
    MenuUnitAnimationContextAccess *runtimeAccess = &gMenuUnitListRuntimeHeader;
    u32 animationResourceId, paletteOffset;
    if (self->animation != 0) return;
    self->animationId = 0;
    if (PartyMenu_GetEntryMode() == 0) {
        if (!fl(self->unit, 0x200) && fl(self->unit, 0x2000)) {
            self->animationId = 0x19;
            runtimeAccess->entryNoticeTrigger = 1;
        }
    } else if (PartyMenu_GetEntryMode() == 4) {
        if (fl(self->unit, 0x8)) self->animationId = 1;
    }
    SpriteInstance_InitForProjection((u8 *)self + 4);
    animationResourceId = Unit_GetDataProperty(self->unit, 0x53);
    paletteOffset = Unit_GetDataProperty(self->unit, 0x57);
    self->animation = SpriteAnim_Create(runtimeAccess->animationManager, animationResourceId, self->animationId, 1, 0);
    SpriteAnim_AddToActiveList(runtimeAccess->animationManager, self->animation);
    SpriteAnim_AttachInstance(self->animation, (u8 *)self + 4);
    SpriteAnim_SetLayerPaletteOffset(self->animation, 0, paletteOffset);
    MenuUnitSprite_UpdateWorldPositionFromTile(self);
    if (fl(self->unit, 0x200)) {
        SpriteInstance_SetColor((u8 *)self + 4, 0x318c);
    }
    if (self->animationId == 0x19 || self->animationId == 1) {
        self->animation->animationFlags |= 0x400;
        self->animation->animationFlags &= ~0x200;
    }
}
