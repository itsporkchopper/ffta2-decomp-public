#include "types.h"

typedef struct {
    u32 handlerAddress;
    u8 pad4[0x24 - 4];
    u8 elementStorage[0x24];
    u8 showTransitionEnabled;
    u8 pad49[7];
    u8 hideTransitionEnabled;
    u8 pad51[0x62 - 0x51];
    u8 transitionState;
    u8 pad63;
    u32 xyScale;
    u16 drawPriority;
    u8 opacityFactor;
    u8 treeSelector;
    u32 packedPivotCoordinates;
    u32 renderDepthBase;
    u32 postRenderDepthSnapshot;
    u32 b0 : 1;
    u32 releaseStorage : 1;
    u32 visible : 1;
    u32 b3 : 4;
    u32 inputDispatchSuppressed : 1;
    u32 b8 : 2;
    u32 busy : 1;
    u32 id : 8;
    u32 rest : 13;
} UiObjectInitAccess;

typedef struct {
    u32 messageId, b, c;
} UiObjectMessageAccess;

extern const UiObjectMessageAccess gUiObjectInitMessageTemplate;
extern void MI_CpuFill8(void *destination, s32 fillByte, u32 byteCount);
extern void UiElements_SetTextBufferSlotBlockCount(void *elementStorage, u8 slotBlockCount);
extern void UiObj_SetRect(UiObjectInitAccess *object, s32 x, s32 y, s32 width, s32 height);
extern void Stub_ReturnZero();
extern void UiObj_CallHandler(UiObjectInitAccess *object, void *message);

void UiObj_InitRecord(UiObjectInitAccess *object, u32 size, u32 handlerAddress, UiObjectMessageAccess *initMessage, u32 releaseStorage, u32 pooledRecord)
{
    UiObjectMessageAccess message = gUiObjectInitMessageTemplate;

    MI_CpuFill8(object, 0, size);
    if (handlerAddress == 0) {
        handlerAddress = (u32)Stub_ReturnZero;
    }
    object->handlerAddress = handlerAddress;
    object->treeSelector = 0;
    object->visible = 1;
    object->releaseStorage = releaseStorage;
    object->inputDispatchSuppressed = 0;
    object->opacityFactor = 0x80;
    object->postRenderDepthSnapshot = 0;
    object->drawPriority = 100;
    object->xyScale = 0x1000;
    if (pooledRecord != 0) {
        object->busy = 1;
        object->id = 0xff;
    }
    object->transitionState = 0;
    object->showTransitionEnabled = 0;
    object->hideTransitionEnabled = 0;
    if (object != 0) {
        UiElements_SetTextBufferSlotBlockCount(object->elementStorage, 0x18);
    }
    if (object != 0) {
        object->renderDepthBase = 0x4650;
    }
    UiObj_SetRect(object, 0, 0, 0x100, 0xc0);
    if (initMessage != 0) {
        message.b = initMessage->b;
        message.c = initMessage->c;
    }
    UiObj_CallHandler(object, &message);
}
