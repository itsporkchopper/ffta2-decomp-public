#include "ui_object.h"



typedef struct { u32 messageId, b, c; } UiObjectMessageAccess;

extern u32 gFrameCounter;
extern const s16 gFxSinCosTable[];
extern void MI_CpuFill8(void *destination, s32 fillValue, u32 byteCount);
extern s32 UiObj_CallHandler(UiObj *object, UiObjectMessageAccess *message);
extern u32 _u32_div_f(u32 dividend, u32 divisor);

s32 UiObj_PollVisibilityTransition(UiObj *object)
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
    if (object->transitionSlots[slotIndex].kind != 0) {
        samplePosition = gFrameCounter - object->transitionStartFrame;
        if (object->transitionDurationFrames > samplePosition) {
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
        samplePosition = object->transitionDurationFrames - samplePosition;
    }
    phaseAngle = _u32_div_f(samplePosition << 14, object->transitionDurationFrames);
    object->transitionCoefficient = gFxSinCosTable[((u16)phaseAngle >> 4) * 2];
done:
    return 0;
}
