#include "ui_object.h"
#include "ui_object_message_template.h"




extern u32 gFrameCounter;
extern const s16 gFxSinCosTable[];
extern s32 UiObj_CallHandler(UiObj *object, UiObjectMessageTemplate *message);
extern u32 _u32_div_f(u32 dividend, u32 divisor);

void UiObj_BeginVisibilityTransition(UiObj *object, s32 show)
{
    UiObjectMessageTemplate message = gUiObjectVisibilityTransitionMessageTemplate;
    u32 duration;
    u32 remainingFrames;
    u32 phaseAngle;

    if (object == 0) {
        return;
    }
    if (show != 0) {
        message.messageId = 3;
        UiObj_CallHandler(object, &message);
        if (object->transitionSlots[0].kind != 0) {
            duration = object->transitionSlots[0].durationFrames;
            switch (object->transitionState) {
            case 0:
            case 1:
                object->transitionDurationFrames = duration;
                object->transitionStartFrame = gFrameCounter;
                object->transitionCoefficient = 0;
                object->visibilityTransitionActive = 1;
                break;
            case 4:
                remainingFrames = object->transitionDurationFrames - (gFrameCounter - object->transitionStartFrame);
                if (duration != object->transitionDurationFrames) {
                    remainingFrames = _u32_div_f(duration * remainingFrames, object->transitionDurationFrames);
                }
                object->transitionDurationFrames = duration;
                object->transitionStartFrame = gFrameCounter - remainingFrames;
                phaseAngle = _u32_div_f(remainingFrames << 14, duration);
                object->transitionCoefficient = gFxSinCosTable[((u16)phaseAngle >> 4) * 2];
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
        if (object->transitionSlots[1].kind != 0) {
            duration = object->transitionSlots[1].durationFrames;
            switch (object->transitionState) {
            case 0:
            case 3:
                object->transitionDurationFrames = duration;
                object->transitionStartFrame = gFrameCounter;
                object->transitionCoefficient = 0x1000;
                object->visibilityTransitionActive = 1;
                break;
            case 2:
                remainingFrames = object->transitionDurationFrames - (gFrameCounter - object->transitionStartFrame);
                if (duration != object->transitionDurationFrames) {
                    remainingFrames = _u32_div_f(duration * remainingFrames, object->transitionDurationFrames);
                }
                object->transitionDurationFrames = duration;
                object->transitionStartFrame = gFrameCounter - remainingFrames;
                phaseAngle = _u32_div_f((duration - remainingFrames) << 14, duration);
                object->transitionCoefficient = gFxSinCosTable[((u16)phaseAngle >> 4) * 2];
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
