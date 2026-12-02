#include "types.h"
#include "sprite_resource.h"
#include "unit_actor.h"
extern BOOL UnitActor_IsBaseOrFlagAnimationId(u32);
void UnitActor_UpdateSinglePieceDrawMode(UnitActor *self, u32 singlePieceRequested)
{
    UnitActor *o = self;
    if (o->animationEntry == 0) return;
    if (singlePieceRequested) {
        if (UnitActor_IsBaseOrFlagAnimationId(o->animationEntry->animation->animationId) || (self->flags & 0x400) || (self->unk_f4 & 0x80)) {
            if (!(self->flags & 0x100)) {
                o->animationEntry->animation->flags |= SPRITE_ANIMATION_FLAG_SINGLE_PIECE;
                return;
            }
        }
    }
    o->animationEntry->animation->flags &= ~SPRITE_ANIMATION_FLAG_SINGLE_PIECE;
}
