#include "types.h"
typedef struct { s32 context; s32 resourceName; u8 f8; u8 f9; u8 fa; u8 fb; } UiDslLoadDescriptorView;
typedef struct { s32 fileEntry; s32 buffer; u8 state; u8 f9; u8 fa; u8 fb; u8 fc; u8 fd; u8 fe; u8 ff; s32 f10; s32 f14; } UiLoadRequestView;
extern s32 Language_GetResourceCode(void);
extern void OS_SPrintf(void *, const char *, ...);
struct UiResourceLoadRequestStorage;
extern struct UiResourceLoadRequestStorage *UiResource_BeginFileLoadRequest(s32 path, s32 heapId);
extern const char gMenuDslLocalizedPathFmt[];
s32 UiDsl_SubmitLoadDescriptor(UiDslLoadDescriptorView *descriptor) {
    u8 path[0x80];
    UiLoadRequestView *request;
    OS_SPrintf(path, gMenuDslLocalizedPathFmt, Language_GetResourceCode(), descriptor->resourceName);
    request = (UiLoadRequestView *)UiResource_BeginFileLoadRequest((s32)path, descriptor->f8 == 2 ? 3 : 6);
    request->fa = 2;
    request->f10 = descriptor->f8;
    request->f10 = descriptor->context;
    request->fd = descriptor->f9;
    request->fe = descriptor->fa;
    request->ff = descriptor->fb;
    if (request->fd != 0 || request->fe != 0 || request->ff != 0) {
        request->fa = 4;
    }
    return request->buffer;
}
