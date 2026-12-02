#include "types.h"
typedef struct { u32 context; u32 resourceName; u8 c; } UiDslLoadDescriptor;
extern void UiDsl_InitLoadDescriptor(UiDslLoadDescriptor *descriptor);
extern s32 UiDsl_SubmitLoadDescriptor(UiDslLoadDescriptor *descriptor);
s32 UiDsl_RequestLoad(u32 context, u32 resourceName, u8 c)
{
    UiDslLoadDescriptor descriptor;
    UiDsl_InitLoadDescriptor(&descriptor);
    descriptor.context = context;
    descriptor.resourceName = resourceName;
    descriptor.c = c;
    return UiDsl_SubmitLoadDescriptor(&descriptor);
}
