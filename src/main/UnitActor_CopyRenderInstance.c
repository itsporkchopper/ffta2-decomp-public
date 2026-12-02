#include "unit_actor.h"
typedef struct { u32 words[21]; } SpriteInstanceWords;
void UnitActor_CopyRenderInstance(UnitActor *actor, SpriteInstance *outInstance)
{
    *(SpriteInstanceWords *)outInstance = *(SpriteInstanceWords *)&actor->instance;
    outInstance->key = outInstance;
    outInstance->unk_08 = 0;
    outInstance->next = 0;
    outInstance->prev = 0;
}
