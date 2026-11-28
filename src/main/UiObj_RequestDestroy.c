#include "types.h"

typedef struct {
    u8 on;
    u8 flag : 1;
    u8 padf : 7;
    u16 f2;
    s16 f4;
    s16 f6;
} Slot;

typedef struct UiObjectDestroyRequestPrefixView {
    u32 f0;
    struct UiObjectDestroyRequestPrefixView *parent;
    struct UiObjectDestroyRequestPrefixView *child[4];
    u8 count;
    u8 idx;
    u8 pad1a[0x48 - 0x1a];
    Slot slots[2];
    s32 f58;
    s32 f5c;
    s16 f60;
    u8 f62;
    u8 f63;
    u32 f64;
    s16 f68;
    u8 pad6a[0x78 - 0x6a];
    u32 attached : 1;
    u32 b1 : 1;
    u32 visible : 1;
    u32 b3 : 1;
    u32 b4 : 1;
    u32 destroyRequested : 1;
    u32 b6 : 1;
    u32 b7 : 1;
    u32 b8 : 1;
    u32 pad9 : 1;
    u32 busy : 1;
    u32 id : 8;
    u32 rest : 13;
} UiObjectDestroyRequestPrefixView;

typedef struct { u32 messageId, b, c; } UiObjectDestroyRequestMessage;

extern const UiObjectDestroyRequestMessage gUiObjectRequestDestroyMessageTemplate;
extern void UiObj_CallHandler(UiObjectDestroyRequestPrefixView *object, UiObjectDestroyRequestMessage *message);
extern void UiObj_Destroy(UiObjectDestroyRequestPrefixView *object);
extern void UiObj_HideTree(UiObjectDestroyRequestPrefixView *object);

void UiObj_RequestDestroy(UiObjectDestroyRequestPrefixView *object)
{
    UiObjectDestroyRequestMessage message;

    if (object == 0) {
        return;
    }
    object->destroyRequested = 1;
    if (object->attached == 0 || object->visible == 0) {
        message = gUiObjectRequestDestroyMessageTemplate;
        UiObj_CallHandler(object, &message);
        UiObj_Destroy(object);
        return;
    }
    UiObj_HideTree(object);
}
