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
    u8 f6a;
    u8 f6b;
    u32 f6c;
    u32 f70;
    u32 f74;
    u32 b0 : 1;
    u32 releaseStorage : 1;
    u32 visible : 1;
    u32 b3 : 4;
    u32 b7 : 1;
    u32 b8 : 2;
    u32 busy : 1;
    u32 id : 8;
    u32 rest : 13;
} UiObjectInitAccess;

typedef struct {
    u32 messageId, b, c;
} UiObjectMessageAccess;

extern const UiObjectMessageAccess gUiObjectInitMessageTemplate;
extern void MI_CpuFill8(void *p, s32 v, u32 n);
extern void UiElements_SetTextBufferSlotBlockCount(void *p, u8 v);
extern void UiObj_SetRect(UiObjectInitAccess *o, s32 a, s32 b, s32 c, s32 d);
extern void Stub_ReturnZero();
extern void UiObj_CallHandler(UiObjectInitAccess *o, void *p);

void UiObj_InitRecord(UiObjectInitAccess *object, u32 size, u32 handlerAddress, UiObjectMessageAccess *initMessage, u32 releaseStorage, u32 pooledRecord)
{
    UiObjectMessageAccess message = gUiObjectInitMessageTemplate;

    MI_CpuFill8(object, 0, size);
    if (handlerAddress == 0) {
        handlerAddress = (u32)Stub_ReturnZero;
    }
    object->handlerAddress = handlerAddress;
    object->f6b = 0;
    object->visible = 1;
    object->releaseStorage = releaseStorage;
    object->b7 = 0;
    object->f6a = 0x80;
    object->f74 = 0;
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
        object->f70 = 0x4650;
    }
    UiObj_SetRect(object, 0, 0, 0x100, 0xc0);
    if (initMessage != 0) {
        message.b = initMessage->b;
        message.c = initMessage->c;
    }
    UiObj_CallHandler(object, &message);
}
