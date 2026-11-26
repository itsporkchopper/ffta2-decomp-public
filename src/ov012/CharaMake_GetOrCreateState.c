#include "types.h"

typedef struct { u32 x; void *p; u8 a; u8 b; u8 c; u8 d; } CharaMakeLoadDescriptorAccess;

extern u8 *gCharaMakeState;
extern u8 gCharaMakeDslResourceName[];
extern u8 *Mem_AllocFromHeap(s32, s32, s32, s32);
extern void MI_CpuFill8(void *, u32, u32);
extern void UiDsl_InitLoadDescriptor(void *);
extern u32 UiDsl_SubmitLoadDescriptor(void *);

u8 *CharaMake_GetOrCreateState(void) {
    CharaMakeLoadDescriptorAccess loadDescriptor;
    u8 *state;
    if (gCharaMakeState == 0) {
        state = Mem_AllocFromHeap(5, 0x38, 2, 1);
        MI_CpuFill8(state, 0, 0x38);
        UiDsl_InitLoadDescriptor(&loadDescriptor);
        loadDescriptor.p = gCharaMakeDslResourceName;
        loadDescriptor.a = 2;
        loadDescriptor.b = 1;
        loadDescriptor.c = 3;
        loadDescriptor.d = 2;
        *(u32 *)state = UiDsl_SubmitLoadDescriptor(&loadDescriptor);
        state[0x25] = 3;
        state[0x26] = 0;
        state[0x28] = 0;
        state[0x27] = 0;
        *(u32 *)(state + 0x30) = 0;
        *(u32 *)(state + 0x34) = 0;
        gCharaMakeState = state;
    }
    return gCharaMakeState;
}
