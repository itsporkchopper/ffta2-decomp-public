#include "types.h"
#include "item_data.h"

typedef struct {
    u8 messageWindowFlagNine;
    u8 requestUpdateComplete;
    u8 gap[2];
    s32 glyphUploadBufferAddress;
    s32 windowObjectId;
} HelpWindowState;

typedef struct {
    u16 contentId;
    s8 unknownOffset2;
    s8 windowVerticalOffset;
    union {
        u16 packed;
        struct {
            u8 isMessage : 1;
            u8 isItem : 1;
            u8 remainingBits : 6;
            u8 unknownOffset5;
        } bits;
    } flags;
} HelpWindowRequest;

/* Retain the byte-array view for the initializer's original stores. */
extern u8 gHelpWindowMessageFlagNineSourceStorage[];
#define HELP_WINDOW_STATE (*(HelpWindowState *)gHelpWindowMessageFlagNineSourceStorage)
extern s32 gHelpWindowObjectId;
extern u32 gHelpWindowResourceAllocationPointer;
extern void *gHelpWindowTaskHandle;
extern HelpWindowRequest gHelpWindowLastRequestStorage;

extern BOOL HelpWindow_IsRequestUpdateComplete(void);
extern s32 HelpWindow_GetState(void);
extern s32 HelpWindow_IsCreated(void);
extern s32 ItemData_IsWeapon(u32);
extern s32 Mem_AllocSigned(s32 heapId, s32 signedSize);
extern s32 Obj_CreateMessageWindow(void *, void *);
extern s32 Obj_GetStateById(s32);
extern s32 Scene_GetCurrentId(void);
extern s32 Text_GetLineLength(u8 *encodedText);
extern s32 Text_GetSizeWithTerminator(u8 *encodedText);
extern u32 Heap_AllocById(s32 heapIndex, u32 sizeBytes);
extern u32 Heap_FreeById(s32 heapIndex, u32 *address);
extern u8 *Msg_GetString(u16, u32, u32);
extern u8 Text_MakeControlArgument(u32, u32);
extern u8 Text_MakeControlCode(u32);
extern void *Task_Create(u32 heapId, u32 entryPoint, s32 stackByteCount, s16 taskId);
extern void EventMessage_InitOwnedTextRecord(u8 *encodedText, u32 byteCount, u32 unused, void *recordOut);
extern void GraphicsHeap_SetGlyphUploadLinearBuffer(u32 address, u32 byteCount);
extern void HelpWindow_CreateFromRequest(HelpWindowRequest *request);
extern void MI_CpuFill8(void *destination, u32 fillByte, u32 byteCount);
extern void Mem_FreeThunk(void *address);
extern void Msg_CopyRecord(u32 messageId, void *recordOut);
extern void Obj_ClearWindowTextById(s32 objectId);
extern void Obj_DestroyById(s32 *objectIdInOut);
extern void Obj_RequestCloseAndDestroyByIdPointer(s32 *objectIdInOut);
extern void Obj_RequestOpenById(s32 objectId);
extern void Obj_SetWindowTextById(s32 objectId, void *buf);
extern void Task_Kill(void *);
extern void Text_Concat(u8 *, u8 *, u8 *);
extern void Text_ConcatenateControlTerminatedStrings(u8 *, u8 *, u8 *);
extern void Text_Copy(u8 *, u8 *);

void HelpWindow_InitializeState(void)
{
    *(s32 *)(gHelpWindowMessageFlagNineSourceStorage + 8) = -1;
    gHelpWindowTaskHandle = 0;
    MI_CpuFill8(&gHelpWindowLastRequestStorage, 0, 6);
    gHelpWindowMessageFlagNineSourceStorage[1] = 1;
    gHelpWindowMessageFlagNineSourceStorage[0] = 1;
}

void HelpWindow_DestroyObjectAndTask(void)
{
    if (HELP_WINDOW_STATE.windowObjectId != -1) Obj_DestroyById(&gHelpWindowObjectId);
    if (gHelpWindowTaskHandle != 0) {
        Task_Kill(gHelpWindowTaskHandle);
        gHelpWindowTaskHandle = 0;
    }
    MI_CpuFill8(&gHelpWindowLastRequestStorage, 0, sizeof(gHelpWindowLastRequestStorage));
    HELP_WINDOW_STATE.requestUpdateComplete = 1;
}

s32 HelpWindow_RequestClose(void)
{
    if (HELP_WINDOW_STATE.windowObjectId == -1 || HELP_WINDOW_STATE.requestUpdateComplete == 0) return 0;
    Obj_RequestCloseAndDestroyByIdPointer(&gHelpWindowObjectId);
    if (gHelpWindowTaskHandle != 0) {
        Task_Kill(gHelpWindowTaskHandle);
        gHelpWindowTaskHandle = 0;
    }
    MI_CpuFill8(&gHelpWindowLastRequestStorage, 0, sizeof(gHelpWindowLastRequestStorage));
    return 1;
}

s32 HelpWindow_IsCreated(void)
{
    return HELP_WINDOW_STATE.windowObjectId != -1;
}

s32 HelpWindow_IsClosed(void)
{
    if (HelpWindow_IsCreated() == 0) {
        if (HelpWindow_GetState() == 6) {
            if (HelpWindow_IsRequestUpdateComplete() != 0) return 1;
        }
    }
    return 0;
}

s32 HelpWindow_IsReady(void)
{
    if (HelpWindow_IsCreated() != 0) {
        if (HelpWindow_GetState() == 3) {
            if (HelpWindow_IsRequestUpdateComplete() != 0) return 1;
        }
    }
    return 0;
}

s32 HelpWindow_GetState(void)
{
    return Obj_GetStateById(HELP_WINDOW_STATE.windowObjectId);
}

#pragma opt_common_subs off
#pragma opt_lifetimes off

#define TAIL(s, n) do { u8 *q; u8 c; (s)[n] = Text_MakeControlCode(0); c = Text_MakeControlArgument(0, 0); q = (s) + (n); q[1] = c; q[2] = 0; } while (0)

static inline BOOL rng1(u32 v)
{
    if (v != 0 && v < 0x19c) return 1;
    return 0;
}
static inline BOOL rng2(u32 v)
{
    if (v >= 0x19c && v < 0x1af) return 1;
    return 0;
}

void HelpWindow_FormatItemText(u8 *encodedTextOut, u32 itemId)
{
    ItemDataRecord *itemRecord = 0;
    u8 *descriptionText;
    s32 terminatorOffset;
    u32 encodedByteCount;
    if (rng1(itemId)) itemRecord = ItemData_GetRecord(itemId);
    if (itemId == 0) {
        encodedTextOut[0] = 0;
    } else if (itemRecord != 0) {
        Text_Copy(encodedTextOut, Msg_GetString(itemRecord->type + 0x4662, 0, 0));
        if (ItemData_IsWeapon(itemId) != 0) {
            if (itemRecord->flags.bits.flag00 == 1) {
                Text_Concat(encodedTextOut, encodedTextOut, Msg_GetString(0x4661, 0, 0));
            } else {
                Text_Concat(encodedTextOut, encodedTextOut, Msg_GetString(0x4660, 0, 0));
            }
        }
        if (itemRecord->unk_04 != 0) {
            Text_Concat(encodedTextOut, encodedTextOut, Msg_GetString(0x465f, 0, 0));
            Text_Concat(encodedTextOut, encodedTextOut, Msg_GetString(itemRecord->unk_04 + 0x46bc, 0, 0));
        }
        terminatorOffset = Text_GetSizeWithTerminator(encodedTextOut) - 1;
        TAIL(encodedTextOut, terminatorOffset);
        if (itemRecord->unk_12 != 0) {
            Text_ConcatenateControlTerminatedStrings(encodedTextOut, encodedTextOut, Msg_GetString(itemRecord->unk_12 + 0x46c4, 0, 0));
            terminatorOffset = Text_GetSizeWithTerminator(encodedTextOut) - 1;
            TAIL(encodedTextOut, terminatorOffset);
        }
    } else if (rng2(itemId)) {
        Text_Copy(encodedTextOut, Msg_GetString(0x4686, 0, 0));
        terminatorOffset = Text_GetSizeWithTerminator(encodedTextOut) - 1;
        TAIL(encodedTextOut, terminatorOffset);
    }
    descriptionText = Msg_GetString(itemId + 0x9858, 0, 0);
    encodedByteCount = Text_GetSizeWithTerminator(encodedTextOut);
    if (encodedByteCount + Text_GetLineLength(descriptionText) <= 0xc8) Text_ConcatenateControlTerminatedStrings(encodedTextOut, encodedTextOut, descriptionText);
}
#undef TAIL
#pragma opt_lifetimes reset
#pragma opt_common_subs reset

typedef struct {
    s32 sizeMode, verticalAnchorMode, transitionMode, frameStyle;
    s16 xPlacementOperand, yPlacementOperand;
    u8 widthOperandPixels, heightPixels;
    u8 pad[2];
    s32 titleSelector, revealDelayMode;
    u32 creationControlBits;
} HelpWindowCreationParameters;

void HelpWindow_CreateFromRequest(HelpWindowRequest *request)
{
    u8 *itemText = 0;
    struct { u32 buf[4]; HelpWindowCreationParameters s; } windowCreation;
    if (HELP_WINDOW_STATE.windowObjectId != -1) return;
    if (request->flags.bits.isMessage == 1) {
        Msg_CopyRecord(request->contentId, windowCreation.buf);
    } else {
        if (request->flags.bits.isItem != 1) return;
        itemText = (u8 *)Mem_AllocSigned(5, 0xc8);
        MI_CpuFill8(itemText, 0, 0xc8);
        HelpWindow_FormatItemText(itemText, request->contentId);
        EventMessage_InitOwnedTextRecord(itemText, Text_GetSizeWithTerminator(itemText), 0, windowCreation.buf);
    }
    MI_CpuFill8(&windowCreation.s, 0, 0x24);
    windowCreation.s.transitionMode = 1;
    windowCreation.s.verticalAnchorMode = 0;
    windowCreation.s.frameStyle = 0;
    windowCreation.s.titleSelector = 0;
    windowCreation.s.revealDelayMode = 1;
    windowCreation.s.creationControlBits |= 8;
    windowCreation.s.xPlacementOperand = 0x7fff;
    windowCreation.s.yPlacementOperand = 0x7fff;
    windowCreation.s.sizeMode = 0;
    windowCreation.s.transitionMode = 1;
    windowCreation.s.yPlacementOperand = request->windowVerticalOffset + 0x14;
    windowCreation.s.widthOperandPixels = 0xfc;
    if (request->flags.bits.isMessage == 1) windowCreation.s.heightPixels = 0x38; else windowCreation.s.heightPixels = 0x48;
    windowCreation.s.creationControlBits = (windowCreation.s.creationControlBits & ~1) | 3;
    windowCreation.s.titleSelector = 0;
    windowCreation.s.creationControlBits = (windowCreation.s.creationControlBits & ~0x200) | ((HELP_WINDOW_STATE.messageWindowFlagNine & 1) << 9);
    if (Scene_GetCurrentId() != 3) windowCreation.s.creationControlBits |= 0x1000;
    GraphicsHeap_SetGlyphUploadLinearBuffer(-1, 0);
    if (HELP_WINDOW_STATE.glyphUploadBufferAddress != -1) {
        windowCreation.s.creationControlBits |= 0x800;
        GraphicsHeap_SetGlyphUploadLinearBuffer(HELP_WINDOW_STATE.glyphUploadBufferAddress, 0x3200);
    }
    HELP_WINDOW_STATE.windowObjectId = Obj_CreateMessageWindow(&windowCreation.s, windowCreation.buf);
    Obj_RequestOpenById(HELP_WINDOW_STATE.windowObjectId);
    if (itemText != 0) Mem_FreeThunk(itemText);
    gHelpWindowLastRequestStorage = *request;
}

void HelpWindow_SetMessageWindowFlagNine(u8 messageWindowFlagNine)
{
    HELP_WINDOW_STATE.messageWindowFlagNine = messageWindowFlagNine;
}

typedef struct { u8 pad[0xc]; void (*wait)(u32); } HelpWindowRecreateTask;
void HelpWindow_RecreateFromRequestTask(HelpWindowRecreateTask *task)
{
    Obj_RequestCloseAndDestroyByIdPointer(&gHelpWindowObjectId);
    do {
        task->wait(1);
    } while (Obj_GetStateById(HELP_WINDOW_STATE.windowObjectId) != 6);
    HelpWindow_CreateFromRequest(&gHelpWindowLastRequestStorage);
    do {
        task->wait(1);
    } while (Obj_GetStateById(HELP_WINDOW_STATE.windowObjectId) != 2);
    HELP_WINDOW_STATE.requestUpdateComplete = 1;
}

void HelpWindow_UpdateFromRequest(HelpWindowRequest *request)
{
    u8 recordBuffer[16];
    void *itemText;
    s32 windowObjectId = HELP_WINDOW_STATE.windowObjectId;
    if (windowObjectId == -1) {
        return;
    }
    if (request->flags.bits.isMessage == 0 && request->flags.bits.isItem == 0) {
        return;
    }
    if (HELP_WINDOW_STATE.requestUpdateComplete == 0) {
        return;
    }
    HELP_WINDOW_STATE.requestUpdateComplete = 0;
    if (gHelpWindowLastRequestStorage.flags.bits.isMessage == 1 && request->flags.bits.isMessage == 1) {
        Obj_ClearWindowTextById(windowObjectId);
        Msg_CopyRecord(request->contentId, recordBuffer);
        GraphicsHeap_SetGlyphUploadLinearBuffer(HELP_WINDOW_STATE.glyphUploadBufferAddress, 0x3200);
        Obj_SetWindowTextById(HELP_WINDOW_STATE.windowObjectId, recordBuffer);
        HELP_WINDOW_STATE.requestUpdateComplete = 1;
    } else if (gHelpWindowLastRequestStorage.flags.bits.isItem == 1 && request->flags.bits.isItem == 1) {
        Obj_ClearWindowTextById(windowObjectId);
        itemText = (u8 *)Mem_AllocSigned(5, 0xc8);
        MI_CpuFill8(itemText, 0, 0xc8);
        HelpWindow_FormatItemText(itemText, request->contentId);
        EventMessage_InitOwnedTextRecord(itemText, Text_GetSizeWithTerminator(itemText), 0, recordBuffer);
        GraphicsHeap_SetGlyphUploadLinearBuffer(HELP_WINDOW_STATE.glyphUploadBufferAddress, 0x3200);
        Obj_SetWindowTextById(HELP_WINDOW_STATE.windowObjectId, recordBuffer);
        Mem_FreeThunk(itemText);
        HELP_WINDOW_STATE.requestUpdateComplete = 1;
    } else {
        Task_Create(5, (u32)HelpWindow_RecreateFromRequestTask, 0x1000, 0xaf);
        HELP_WINDOW_STATE.requestUpdateComplete = 0;
    }
    gHelpWindowLastRequestStorage = *request;
}

BOOL HelpWindow_IsRequestUpdateComplete(void)
{
    return HELP_WINDOW_STATE.requestUpdateComplete != 0;
}

void HelpWindow_EnsureResourceAllocation(void)
{
    if (HELP_WINDOW_STATE.glyphUploadBufferAddress != -1) {
        return;
    }
    if (Scene_GetCurrentId() == 3) {
        HELP_WINDOW_STATE.glyphUploadBufferAddress = Heap_AllocById(8, 0x3200);
    } else {
        HELP_WINDOW_STATE.glyphUploadBufferAddress = Heap_AllocById(1, 0x3200);
    }
}

void HelpWindow_ReleaseResourceAllocation(void)
{
    if (HELP_WINDOW_STATE.glyphUploadBufferAddress == -1) {
        return;
    }
    if (Scene_GetCurrentId() == 3) {
        Heap_FreeById(8, &gHelpWindowResourceAllocationPointer);
    } else {
        Heap_FreeById(1, &gHelpWindowResourceAllocationPointer);
    }
    HELP_WINDOW_STATE.glyphUploadBufferAddress = -1;
    GraphicsHeap_SetGlyphUploadLinearBuffer(-1, 0);
}
