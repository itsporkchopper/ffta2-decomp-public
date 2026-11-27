#include "types.h"

typedef struct {
    u8 pad0[0x144];
    u32 w144;
} MenuSpriteAnimationFlagsAccess;

typedef struct {
    void *unit;
    u8 pad4[0x58 - 4];
    MenuSpriteAnimationFlagsAccess *animation;
    u8 pad5c[0x6c - 0x5c];
    u16 h6c;
    u8 pad6e[0x70 - 0x6e];
} MenuSpriteEntryAccess;

typedef struct {
    u8 pad0[8];
    MenuSpriteEntryAccess *entries;
    u8 pad0c[4];
    void *animationManager;
    u8 pad14[0x145 - 0x14];
} MenuSpriteContextAccess;

extern MenuSpriteContextAccess gMenuUnitListRuntimeHeader;
extern u32 Unit_GetProperty(void *, s32);
extern u32 UnitData_GetProperty(u32, u32, u32);
extern MenuSpriteAnimationFlagsAccess *SpriteAnim_Create(void *, u32, u32, s32, s32);
extern void SpriteAnim_AddToActiveList(void *, void *);

void MenuUnitSprite_CreateAnimationFromEntry(MenuSpriteEntryAccess *self, u32 a) {
    MenuSpriteContextAccess *context = &gMenuUnitListRuntimeHeader;
    MenuSpriteEntryAccess *extraEntry = &context->entries[((s8 *)context)[0x145] + 1];
    u32 r;
    if (extraEntry->animation != 0) return;
    r = Unit_GetProperty(self->unit, 4);
    r = UnitData_GetProperty(r & 0xff, a, 0x53);
    extraEntry->animation = SpriteAnim_Create(context->animationManager, r, self->h6c, 1, 0);
    SpriteAnim_AddToActiveList(context->animationManager, extraEntry->animation);
    if ((extraEntry->h6c = self->h6c) == 0x19 || extraEntry->h6c == 1) {
        extraEntry->animation->w144 |= 0x400;
        extraEntry->animation->w144 &= ~0x200;
    }
}
