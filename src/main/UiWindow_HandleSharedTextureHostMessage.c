#include "types.h"

typedef struct {
    u32 faceTextureHandle;
    u8 b4;
    u8 pad5[3];
    s32 flag : 1;
    s32 rest : 31;
} UiFaceTextureSlotView;

typedef struct {
    u32 faceTextureHandle;
    u8 referenceCount;
    u8 pad5[3];
    u32 flagWord;
} UiFaceTextureSlotWordView;

typedef struct {
    u8 pad[0x7c];
    UiFaceTextureSlotView faceTextureSlots[2];
} UiSharedTextureHostView;

typedef struct {
    u8 pad[0x7c];
    UiFaceTextureSlotWordView faceTextureSlots[2];
} UiSharedTextureHostWordView;

typedef struct {
    u8 pad[0x24];
    UiSharedTextureHostView *sharedTextureHost;
} UiSharedTextureHostRegistryView;

typedef struct {
    u32 messageId;
} Msg;

extern UiSharedTextureHostRegistryView gUiWindows;

extern void UiObj_SetRect(void *object, u16 x, u16 y, s32 width, u16 height);
extern void UiObj_ShowTree(void *treeCursor);
extern s32 UiTexture_IsLoadRequestInactive(u32 texture);
extern void UiTexture_ReleaseIfPresent(u32 texture);
extern void UiWindow_ReleaseUnusedFaceTexture(UiFaceTextureSlotView *faceTextureSlot);
extern u32 Stub_ReturnZero(void *o, s32 v);

#pragma opt_strength_reduction off
#pragma opt_common_subs off
u32 UiWindow_HandleSharedTextureHostMessage(UiSharedTextureHostWordView *object, Msg *message)
{

    switch (message->messageId) {
    case 1:
    {
        s32 i;
        u32 z;
        gUiWindows.sharedTextureHost = (UiSharedTextureHostView *)object;
        z = i = 0;
        goto c1;
    b1:
        object->faceTextureSlots[i].faceTextureHandle = z;
        object->faceTextureSlots[i].referenceCount = z;
        object->faceTextureSlots[i].flagWord = z;
        i++;
    c1:
        if (i < 2) goto b1;
        UiObj_SetRect(object, 0, 0, 0x100, 0xc0);
        UiObj_ShowTree(object);
        break;
    }
    case 8:
    {
        s32 i;
        UiFaceTextureSlotView *faceTextureSlot;
        i = 0;
        goto c2;
    b2:
        faceTextureSlot = &gUiWindows.sharedTextureHost->faceTextureSlots[i];
        if (faceTextureSlot->faceTextureHandle != 0) {
            if (faceTextureSlot->flag != 0) {
                if (UiTexture_IsLoadRequestInactive(faceTextureSlot->faceTextureHandle) == 0) {
                    faceTextureSlot->flag = 0;
                }
            }
            UiWindow_ReleaseUnusedFaceTexture(faceTextureSlot);
        }
        i++;
    c2:
        if (i < 2) goto b2;
        break;
    }
    case 2:
    {
        s32 i;
        UiFaceTextureSlotView *faceTextureSlot;
        u32 z;
        i = z = 0;
        goto c3;
    b3:
        faceTextureSlot = &gUiWindows.sharedTextureHost->faceTextureSlots[i];
        if (faceTextureSlot->faceTextureHandle != 0) {
            UiTexture_ReleaseIfPresent(faceTextureSlot->faceTextureHandle);
            faceTextureSlot->faceTextureHandle = z;
        }
        i++;
    c3:
        if (i < 2) goto b3;
        gUiWindows.sharedTextureHost = 0;
        break;
    }
    default:
        return Stub_ReturnZero(object, 0);
    }
    return 0;
}
