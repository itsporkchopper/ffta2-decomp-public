#include "types.h"

typedef struct { s32 f0; s32 f4; s32 f8; } Q;
typedef struct { u8 p[0xc]; void (*cb)(s32); } Self;
extern Q *data_ov013_0213d190;
extern u8 data_ov013_0213d18e;
extern u8 data_ov013_021381c8[];
extern u8 data_ov013_021381d4[];
extern u32 data_0212f280;

extern Q *Mem_AllocFromHeap(s32 a, s32 b, s32 c, s32 d);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void UiDsl_InitLoadDescriptor(void *a);
extern s32 UiDsl_SubmitLoadDescriptor(void *a);
extern u32 UiLayout_Load(void *a, s32 b);
extern s32 UiResource_AreLoadsComplete(void);
extern void func_020e0f28(void);
extern s32 UiObj_Create(s32 a, s32 b, void *c, s32 d);
extern void UiObj_SetVisible(s32 a, s32 b);
extern s32 func_ov013_02134640(void);

void Wireless_InitUi(Self *self)
{
    struct { u32 a; u32 b; u8 c, d, e, f; } sp;
    data_ov013_0213d190 = Mem_AllocFromHeap(5, 0xc, 3, 1);
    MI_CpuFill8(data_ov013_0213d190, 0, 0xc);
    data_ov013_0213d18e = 0;
    UiDsl_InitLoadDescriptor(&sp);
    sp.b = (u32)data_ov013_021381c8;
    sp.c = 2;
    sp.d = 3;
    sp.e = 2;
    data_ov013_0213d190->f0 = UiDsl_SubmitLoadDescriptor(&sp);
    if (data_0212f280 == 0) {
        data_0212f280 = UiLayout_Load(data_ov013_021381d4, 2);
    }
    for (;;) {
        if (UiResource_AreLoadsComplete() != 0) break;
        self->cb(1);
    }
    func_020e0f28();
    data_ov013_0213d190->f4 = UiObj_Create(0, 0x7c, func_ov013_02134640, 0);
    UiObj_SetVisible(data_ov013_0213d190->f4, 0);
}
