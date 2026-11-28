#include "types.h"

typedef struct {
    u8 transitionKind;
    u8 opacityScalingEnabled : 1;
    u8 padf : 7;
    u16 duration;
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
    u32 visible : 1;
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

extern const UiObjectMessageAccess gUiObjectVisibilityTransitionMessageTemplate;
extern u32 gFrameCounter;
extern const s16 gFxSinCosFirstQuadrantView[];
extern s32 UiObj_CallHandler(UiObjectTransitionAccess *object, UiObjectMessageAccess *message);
extern u32 _u32_div_f(u32 dividend, u32 divisor);

void UiObj_BeginVisibilityTransition(UiObjectTransitionAccess *object, s32 show)
{
    UiObjectMessageAccess message = gUiObjectVisibilityTransitionMessageTemplate;
    u32 duration;
    u32 remainingFrames;
    u32 phaseAngle;

    if (object == 0) {
        return;
    }
    if (show != 0) {
        message.messageId = 3;
        UiObj_CallHandler(object, &message);
        if (object->slots[0].transitionKind != 0) {
            duration = object->slots[0].duration;
            switch (object->transitionState) {
            case 0:
            case 1:
                object->transitionDuration = duration;
                object->transitionStartCounter = gFrameCounter;
                object->transitionCoefficient = 0;
                object->visibilityTransitionActive = 1;
                break;
            case 4:
                remainingFrames = object->transitionDuration - (gFrameCounter - object->transitionStartCounter);
                if (duration != object->transitionDuration) {
                    remainingFrames = _u32_div_f(duration * remainingFrames, object->transitionDuration);
                }
                object->transitionDuration = duration;
                object->transitionStartCounter = gFrameCounter - remainingFrames;
                phaseAngle = _u32_div_f(remainingFrames << 14, duration);
                object->transitionCoefficient = gFxSinCosFirstQuadrantView[((u16)phaseAngle >> 4) * 2];
                break;
            default:
                return;
            }
        }
        object->transitionState = 2;
        object->activeTransitionIndex = 0;
    } else {
        message.messageId = 4;
        UiObj_CallHandler(object, &message);
        if (object->visible == 0) goto off;
        if (object->slots[1].transitionKind != 0) {
            duration = object->slots[1].duration;
            switch (object->transitionState) {
            case 0:
            case 3:
                object->transitionDuration = duration;
                object->transitionStartCounter = gFrameCounter;
                object->transitionCoefficient = 0x1000;
                object->visibilityTransitionActive = 1;
                break;
            case 2:
                remainingFrames = object->transitionDuration - (gFrameCounter - object->transitionStartCounter);
                if (duration != object->transitionDuration) {
                    remainingFrames = _u32_div_f(duration * remainingFrames, object->transitionDuration);
                }
                object->transitionDuration = duration;
                object->transitionStartCounter = gFrameCounter - remainingFrames;
                phaseAngle = _u32_div_f((duration - remainingFrames) << 14, duration);
                object->transitionCoefficient = gFxSinCosFirstQuadrantView[((u16)phaseAngle >> 4) * 2];
                break;
            default:
                return;
            }
        }
        object->transitionState = 4;
        object->activeTransitionIndex = 1;
        return;
    off:
        object->transitionState = 1;
        object->activeTransitionIndex = 0xff;
    }
}
