#include "types.h"

typedef struct { u32 x; void *p; u8 a; u8 b; u8 c; u8 d; } S;

extern u8 *data_ov012_021375c0;
extern u8 data_ov012_021375a0[];
extern u8 *Mem_AllocFromHeap(s32, s32, s32, s32);
extern void MI_CpuFill8(void *, u32, u32);
extern void UiDsl_InitLoadDescriptor(void *);
extern u32 UiDsl_SubmitLoadDescriptor(void *);

u8 *CharaMake_GetOrCreateState(void) {
    S s;
    u8 *p;
    if (data_ov012_021375c0 == 0) {
        p = Mem_AllocFromHeap(5, 0x38, 2, 1);
        MI_CpuFill8(p, 0, 0x38);
        UiDsl_InitLoadDescriptor(&s);
        s.p = data_ov012_021375a0;
        s.a = 2;
        s.b = 1;
        s.c = 3;
        s.d = 2;
        *(u32 *)p = UiDsl_SubmitLoadDescriptor(&s);
        p[0x25] = 3;
        p[0x26] = 0;
        p[0x28] = 0;
        p[0x27] = 0;
        *(u32 *)(p + 0x30) = 0;
        *(u32 *)(p + 0x34) = 0;
        data_ov012_021375c0 = p;
    }
    return data_ov012_021375c0;
}
