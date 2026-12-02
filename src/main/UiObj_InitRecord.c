#include "ui_object.h"
#include "ui_object_message_template.h"



extern void MI_CpuFill8(void *destination, s32 fillByte, u32 byteCount);
extern void UiElements_SetTextBufferSlotBlockCount(void *elementStorage, u8 slotBlockCount);
extern void UiObj_SetRect(UiObj *object, s32 x, s32 y, s32 width, s32 height);
extern void Stub_ReturnZero();
extern void UiObj_CallHandler(UiObj *object, void *message);

void UiObj_InitRecord(UiObj *object, u32 size, u32 handlerAddress, UiObjectMessageTemplate *initMessage, u32 releaseStorage, u32 pooledRecord)
{
    UiObjectMessageTemplate message = gUiObjectInitMessageTemplate[0];

    MI_CpuFill8(object, 0, size);
    if (handlerAddress == 0) {
        handlerAddress = (u32)Stub_ReturnZero;
    }
    object->handler = (s32 (*)(UiObj *, void *))handlerAddress;
    object->treeSelector = 0;
    object->visible = 1;
    object->releaseStorage = releaseStorage;
    object->dispatchSuppressed = 0;
    object->opacityFactor = 0x80;
    object->postRenderDepthSnapshot = 0;
    object->drawPriority = 100;
    object->xyScale = 0x1000;
    if (pooledRecord != 0) {
        object->pooledSlotInUse = 1;
        object->poolSlotId = 0xff;
    }
    object->transitionState = 0;
    object->transitionSlots[0].kind = 0;
    object->transitionSlots[1].kind = 0;
    if (object != 0) {
        UiElements_SetTextBufferSlotBlockCount(&object->elementStorage, 0x18);
    }
    if (object != 0) {
        object->renderDepthBase = 0x4650;
    }
    UiObj_SetRect(object, 0, 0, 0x100, 0xc0);
    if (initMessage != 0) {
        message.argument0 = initMessage->argument0;
        message.argument1 = initMessage->argument1;
    }
    UiObj_CallHandler(object, &message);
}
