#include "types.h"

typedef struct {
    u8 on;
    u8 flag : 1;
    u8 padf : 7;
    u16 f2;
    s16 f4;
    s16 f6;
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
    u32 b8 : 1;
    u32 pad9 : 1;
    u32 busy : 1;
    u32 id : 8;
    u32 rest : 13;
} UiObjectTransitionAccess;

typedef struct { u32 messageId, b, c; } UiObjectMessageAccess;

extern u32 gFrameCounter;
extern const s16 gFxSinCosFirstQuadrantView[];
extern void MI_CpuFill8(void *p, s32 v, u32 n);
extern s32 UiObj_CallHandler(UiObjectTransitionAccess *o, UiObjectMessageAccess *v);
extern u32 _u32_div_f(u32 a, u32 b);

s32 UiObj_PollVisibilityTransition(UiObjectTransitionAccess *object)
{
    UiObjectMessageAccess message;
    u32 slotIndex;
    u32 samplePosition;
    s32 complete;
    u32 q;

    if (object == 0) {
        return 1;
    }
    slotIndex = object->activeTransitionIndex;
    if (slotIndex == 0xff) goto done;
    samplePosition = 0;
    complete = 1;
    if (object->slots[slotIndex].on != 0) {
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
        object->b8 = 0;
        return 1;
    }
    if (slotIndex == 1) {
        samplePosition = object->transitionDuration - samplePosition;
    }
    q = _u32_div_f(samplePosition << 14, object->transitionDuration);
    object->transitionCoefficient = gFxSinCosFirstQuadrantView[((u16)q >> 4) * 2];
done:
    return 0;
}
