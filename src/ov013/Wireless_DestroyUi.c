#include "types.h"

typedef struct { u32 a; u32 b; } G;
extern G *data_ov013_0213d190;
extern u32 data_0212f280;
extern void UiObj_RequestDestroy(void);
extern s32 UiObj_TestRegistryAbsence(u32 a);
extern void func_020e0f6c(void);
extern void UiResource_FreeLoadedData(u32 a);
extern void Mem_Free(void *a);

void Wireless_DestroyUi(u32 *a)
{
    if (data_ov013_0213d190->b != 0) {
        u32 q;
        UiObj_RequestDestroy();
        q = data_ov013_0213d190->b;
        for (;;) {
            if (UiObj_TestRegistryAbsence(q) != 0) break;
            ((void (*)(s32))a[3])(1);
        }
        data_ov013_0213d190->b = 0;
    }
    func_020e0f6c();
    UiResource_FreeLoadedData(data_ov013_0213d190->a);
    UiResource_FreeLoadedData(data_0212f280);
    data_0212f280 = 0;
    Mem_Free(data_ov013_0213d190);
    data_ov013_0213d190 = 0;
}
