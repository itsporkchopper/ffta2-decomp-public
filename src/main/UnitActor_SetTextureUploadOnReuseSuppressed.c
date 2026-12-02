#include "types.h"
#include "sprite_resource.h"
#include "unit_actor.h"
void UnitActor_SetTextureUploadOnReuseSuppressed(UnitActor *actor, s32 suppressed)
{
    UnitActor *p = actor;
    p->unk_f4 &= ~2;
    if (suppressed != 0) p->unk_f4 |= 2;
    if (p->animationEntry == 0) return;
    p->animationEntry->animation->flags &= ~SPRITE_ANIMATION_FLAG_NO_REUSE_TEXTURE_UPLOAD;
    if (suppressed == 0) return;
    p->animationEntry->animation->flags |= SPRITE_ANIMATION_FLAG_NO_REUSE_TEXTURE_UPLOAD;
}
