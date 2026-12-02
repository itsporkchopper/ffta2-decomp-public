#ifndef FFTA2_UNIT_ACTOR_STATUS_ICON_ANIMATION_H
#define FFTA2_UNIT_ACTOR_STATUS_ICON_ANIMATION_H

#include "assert_size.h"
#include "types.h"

typedef struct UnitActorStatusIconAnimation {
    u32 statusFlagBits[3];
    u32 frameCounter;
    u32 scaleFx12;
    u8 statusCount;
    u8 selectedStatusFlag;
    s8 iconYOffset;
    u8 visibleFrameCount;
    u8 hiddenFrameCount;
    u8 unk_19[3];
} UnitActorStatusIconAnimation;
SYSTEM_DATA_ASSERT_SIZE(UnitActorStatusIconAnimation, 0x1c);

BOOL UnitActor_StepStatusIconAnimation(UnitActorStatusIconAnimation *animation);
void UnitActor_RebuildStatusIconSelection(void *unit, UnitActorStatusIconAnimation *animation, s32 requireIconMapping);
u32 UnitActor_GetSelectedStatusIconOrdinal(UnitActorStatusIconAnimation *animation);

#endif
