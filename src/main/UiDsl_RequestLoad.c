#include "types.h"
typedef struct { u32 context; u32 resourceName; u8 c; } UiDslLoadDescriptor;
extern void UiDsl_InitLoadDescriptor(UiDslLoadDescriptor *t);
extern void UiDsl_SubmitLoadDescriptor(UiDslLoadDescriptor *t);
void UiDsl_RequestLoad(u32 context, u32 resourceName, u8 c)
{
    UiDslLoadDescriptor descriptor;
    UiDsl_InitLoadDescriptor(&descriptor);
    descriptor.context = context;
    descriptor.resourceName = resourceName;
    descriptor.c = c;
    UiDsl_SubmitLoadDescriptor(&descriptor);
}
