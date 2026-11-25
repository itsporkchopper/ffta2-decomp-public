#include "types.h"

typedef struct { u8 pad[0xc]; void (*cb)(s32); } C;
typedef struct { u32 x; void *p; u8 a; u8 b; u8 c; u8 d; } S;
typedef struct { u16 a; u16 b; } L;

typedef struct {
    u32 w0;
    u32 w4;
    u32 w8;
    u32 wc;
    u32 w10;
    u32 w14;
    u8 pad18[0x30 - 0x18];
    void *w30;
} G;

extern G *gSaveMenu;
extern void *data_ov009_02134e68;
extern void *data_ov009_02134e64;
extern u8 data_ov009_02134e60;
extern u8 data_ov009_02134e62[];
extern u8 data_ov009_02134e00[];
extern u8 data_ov009_02134e0c[];
extern u8 data_ov009_02134e18[];
extern u8 data_ov009_02134e24[];
extern u8 data_ov009_02134e30[];
extern u8 data_ov009_02134e3c[];
extern u8 data_ov009_02134e44[];
extern u32 data_0212f280;

extern void SoftReset_SetInhibit(s32 a);
extern s32 FileEntry_AreAllDone(void);
extern void func_02020070(s32 a);
extern void *Mem_AllocFromHeap(s32 a, s32 b, s32 c, s32 d);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern L *Scene_GetPreviousState(void);
extern void func_0210cec4(s32 a);
extern void func_020210b4(s32 a);
extern void GraphicsHeap_Init(s32 a);
extern void MenuGraphics_ResetSubDisplay(void);
extern void func_020838e4(s32 a);
extern u32 Task_Create(s32 a, void *f, s32 b, s32 c);
extern void func_02083fd0(void);
extern void func_020840a0(void);
extern void func_ov000_01ffb4f0(void);
extern void func_0208f96c(void);
extern u32 UiTexture_GetOrLoad(s32 a, void *p, s32 b, s32 c);
extern void UiDsl_InitLoadDescriptor(void *p);
extern u32 UiDsl_SubmitLoadDescriptor(void *p);
extern u32 UiLayout_Load(void *p, s32 a);
extern s32 UiResource_AreLoadsComplete(void);
extern void *EventAudio_LoadMidi(s32 a);
extern s32 SndPlayer_FinishArchiveLoad(void *a);
extern void func_020e0f28(void);
extern void *UiObj_Create(s32 a, s32 b, void *f, s32 c);
extern void func_0201f698(s32 a);
extern s32 func_0210cf9c(void *p);
extern u32 CARD_GetBackupTotalSize(void);
extern void SaveMenu_HandleWindowMessage(void);

u32 SaveMenu_Initialize(C *c)
{
    L l;
    S s;
    s32 one;
    s32 r;

    SoftReset_SetInhibit(1);
    one = 1;
    for (;;) {
        if (FileEntry_AreAllDone()) break;
        c->cb(one);
    }
    func_02020070(0x40000);
    data_ov009_02134e68 = Mem_AllocFromHeap(6, 0x3408, 3, 1);
    data_ov009_02134e64 = Mem_AllocFromHeap(6, 0x3408, 3, 1);
    gSaveMenu = Mem_AllocFromHeap(6, 0x264, 3, 1);
    MI_CpuFill8(gSaveMenu, 0, 0x264);
    data_ov009_02134e60 = 9;
    l = *Scene_GetPreviousState();
    if (l.a == 2 || l.a == 10) {
        func_0210cec4(2);
        data_ov009_02134e60 = 9;
    }
    if (l.a == 4) {
        data_ov009_02134e60 = 4;
    }
    func_020210b4(4);
    GraphicsHeap_Init(8);
    MenuGraphics_ResetSubDisplay();
    func_020838e4(8);
    gSaveMenu->w8 = Task_Create(6, func_02083fd0, 0, 0xa9);
    gSaveMenu->wc = Task_Create(6, func_020840a0, 0, 0xad);
    gSaveMenu->w10 = Task_Create(6, func_ov000_01ffb4f0, 0, 0xb0);
    gSaveMenu->w14 = Task_Create(6, func_0208f96c, 0, 0xac);
    UiTexture_GetOrLoad(0, data_ov009_02134e00, 2, 0);
    UiTexture_GetOrLoad(0, data_ov009_02134e0c, 2, 0);
    UiTexture_GetOrLoad(0, data_ov009_02134e18, 2, 0);
    UiTexture_GetOrLoad(0, data_ov009_02134e24, 2, 0);
    UiTexture_GetOrLoad(0, data_ov009_02134e30, 2, 0);
    UiDsl_InitLoadDescriptor(&s);
    s.p = data_ov009_02134e3c;
    s.a = 1;
    s.b = 1;
    s.c = 3;
    s.d = 2;
    gSaveMenu->w0 = UiDsl_SubmitLoadDescriptor(&s);
    data_0212f280 = UiLayout_Load(data_ov009_02134e44, 2);
    one = 1;
    for (;;) {
        if (UiResource_AreLoadsComplete()) break;
        c->cb(one);
    }
    gSaveMenu->w30 = EventAudio_LoadMidi(0x2c);
    one = 1;
    for (;;) {
        if (SndPlayer_FinishArchiveLoad(gSaveMenu->w30)) break;
        c->cb(one);
    }
    func_020e0f28();
    gSaveMenu->w4 = (u32)UiObj_Create(0, 0x1c4, SaveMenu_HandleWindowMessage, 0);
    one = 1;
    for (;;) {
        if (FileEntry_AreAllDone()) break;
        c->cb(one);
    }
    func_02020070(0x800);
    func_0201f698(1);
    r = func_0210cf9c(data_ov009_02134e62);
    if (r < 0) {
        return 0;
    }
    return CARD_GetBackupTotalSize() >= 0xfe28;
}
