#include "types.h"

typedef struct { u8 pad[0xc]; void (*cb)(s32); } C;

typedef struct {
    u32 w0;
    void *w4;
    void *w8;
    void *wc;
    void *w10;
    void *w14;
    u8 pad18[0x30 - 0x18];
    void *w30;
} G;

extern G *gSaveMenu;
extern u16 data_ov009_02134e62;
extern void *data_ov009_02134e68;
extern void *data_ov009_02134e64;
extern u32 data_0212f280;

extern void SndPlayer_FadeVolume(void *a, s32 b, s32 c);
extern void func_0208a55c(s32 a, s32 b, s32 c);
extern s32 func_0208a5bc(void);
extern void SndPlayer_UnloadArchive(void *a);
extern void OS_ReleaseLockID(u32 a);
extern void func_0201f698(s32 a);
extern void UiObj_RequestDestroy(void *a);
extern s32 UiObj_TestRegistryAbsence(void *a);
extern void func_020e0f6c(void);
extern s32 func_0210cea4(void);
extern void func_02112c40(void *a, s32 b);
extern void Task_Kill(void *a);
extern void func_02083d20(void);
extern void UiResource_FreeLoadedData(u32 a);
extern void func_020a2c4c(void);
extern void UiResource_ReleaseAllLoadRequests(void);
extern void func_020b1950(void);
extern void Mem_Free(void *a);
extern void GraphicsHeap_Shutdown(void);
extern void func_020cab94(void);
extern void SoftReset_ClearInhibit(s32 a);

void func_ov009_021339fc(C *c)
{
    s32 one;
    void *p;

    SndPlayer_FadeVolume(gSaveMenu->w30, 0x1e, 0);
    func_0208a55c(1, 0x1e, 0);
    one = 1;
    for (;;) {
        if (func_0208a5bc()) break;
        c->cb(one);
    }
    SndPlayer_UnloadArchive(gSaveMenu->w30);
    OS_ReleaseLockID(data_ov009_02134e62);
    data_ov009_02134e62 = 0;
    func_0201f698(0);
    UiObj_RequestDestroy(gSaveMenu->w4);
    one = 1;
    p = gSaveMenu->w4;
    for (;;) {
        if (UiObj_TestRegistryAbsence(p)) break;
        c->cb(one);
    }
    func_020e0f6c();
    if (func_0210cea4() == 2) {
        func_02112c40(c, 1);
    }
    one = 1;
    p = 0;
    for (;;) {
        if (UiObj_TestRegistryAbsence(p)) break;
        c->cb(one);
    }
    Task_Kill(gSaveMenu->w8);
    Task_Kill(gSaveMenu->wc);
    Task_Kill(gSaveMenu->w10);
    Task_Kill(gSaveMenu->w14);
    func_02083d20();
    UiResource_FreeLoadedData(gSaveMenu->w0);
    UiResource_FreeLoadedData(data_0212f280);
    data_0212f280 = 0;
    func_020a2c4c();
    UiResource_ReleaseAllLoadRequests();
    func_020b1950();
    Mem_Free(data_ov009_02134e68);
    Mem_Free(data_ov009_02134e64);
    Mem_Free(gSaveMenu);
    GraphicsHeap_Shutdown();
    if (func_0210cea4() == 2) {
        func_020cab94();
    }
    SoftReset_ClearInhibit(1);
}
