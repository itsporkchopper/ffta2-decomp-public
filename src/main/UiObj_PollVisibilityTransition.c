#include "types.h"

typedef struct {
    u8 transitionKind;
    u8 opacityScalingEnabled : 1;
    u8 padf : 7;
    u16 durationFrames;
    s16 xOffset;
    s16 yOffset;
} UiTransitionSlotAccess;

typedef struct UiObjectTransitionAccess {
    u32 f0;
    struct UiObjectTransitionAccess *parent;
    struct UiObjectTransitionAccess *child[4];
    u8 count;
    u8 idx;
    u8 pad1a[0x48 - 0x1a];
    UiTransitionSlotAccess slots[2];
    s32 transitionDuration;
    s32 transitionStartCounter;
    s16 transitionCoefficient;
    u8 transitionState;
    u8 activeTransitionIndex;
    u32 f64;
    s16 f68;
    u8 pad6a[0x78 - 0x6a];
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
    u32 b4 : 1;
    u32 b5 : 1;
    u32 b6 : 1;
    u32 b7 : 1;
    u32 visibilityTransitionActive : 1;
    u32 pad9 : 1;
    u32 busy : 1;
    u32 id : 8;
    u32 rest : 13;
} UiObjectTransitionAccess;

typedef struct { u32 messageId, b, c; } UiObjectMessageAccess;

extern u32 gFrameCounter;
extern const s16 gFxSinCosFirstQuadrantView[];
extern void MI_CpuFill8(void *destination, s32 fillValue, u32 byteCount);
extern s32 UiObj_CallHandler(UiObjectTransitionAccess *object, UiObjectMessageAccess *message);
extern u32 _u32_div_f(u32 dividend, u32 divisor);

s32 UiObj_PollVisibilityTransition(UiObjectTransitionAccess *object)
{
    UiObjectMessageAccess message;
    u32 slotIndex;
    u32 samplePosition;
    s32 complete;
    u32 phaseAngle;

    if (object == 0) {
        return 1;
    }
    slotIndex = object->activeTransitionIndex;
    if (slotIndex == 0xff) goto done;
    samplePosition = 0;
    complete = 1;
    if (object->slots[slotIndex].transitionKind != 0) {
        samplePosition = gFrameCounter - object->transitionStartCounter;
        if (object->transitionDuration > samplePosition) {
            object->transitionCoefficient = 0x1000;
            complete = 0;
        }
    }
    if (complete != 0) {
        MI_CpuFill8(&message, 0, 12);
        if (slotIndex == 0) {
            object->transitionState = 3;
            message.messageId = 5;
        } else {
            object->transitionState = 1;
            message.messageId = 6;
        }
        UiObj_CallHandler(object, &message);
        object->activeTransitionIndex = 0xff;
        object->visibilityTransitionActive = 0;
        return 1;
    }
    if (slotIndex == 1) {
        samplePosition = object->transitionDuration - samplePosition;
    }
    phaseAngle = _u32_div_f(samplePosition << 14, object->transitionDuration);
    object->transitionCoefficient = gFxSinCosFirstQuadrantView[((u16)phaseAngle >> 4) * 2];
done:
    return 0;
}
