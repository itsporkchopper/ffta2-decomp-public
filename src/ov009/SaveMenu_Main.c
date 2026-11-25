#include "types.h"

typedef struct { u8 pad[0xc]; void (*cb)(s32); } C;

typedef struct {
    u8 pad[0x30];
    s32 w30;
} G;

extern G *gSaveMenu;
extern s8 data_ov009_02134e60;

extern void func_0210ceb4(s32 a);
extern void SaveMenu_Initialize(C *c);
extern void SaveMenu_LoadSlotSummaries(C *c, s32 *out);
extern void SndPlayer_FadeVolume(s32 a, s32 b, s32 c);
extern void SndPlayer_Start(s32 a, s32 b);
extern void func_0208a55c(s32 a, s32 b, s32 c);
extern s32 func_0208a5bc(void);
extern s32 func_0210ced4(void);
extern u32 SaveMenu_LoadSlot(C *c);
extern u32 SaveMenu_WriteSlot(C *c);
extern u32 SaveMenu_RewriteSlotWithFlags(C *c);
extern void func_0210dd04(C *c, u32 a);
extern void func_ov009_02134c7c(C *c, u32 a);
extern s32 func_0210d460(void);
extern void SaveMenu_Shutdown(C *c);

s8 SaveMenu_Main(C *c)
{
    s32 local;
    s32 r;

    func_0210ceb4(0);
    SaveMenu_Initialize(c);
    SaveMenu_LoadSlotSummaries(c, &local);
    SndPlayer_FadeVolume(gSaveMenu->w30, 1, 0x64);
    SndPlayer_Start(gSaveMenu->w30, 0);
    func_0208a55c(0x20, 0x1e, 0);
    for (;;) {
        if (func_0208a5bc() != 0) break;
        c->cb(1);
    }
    switch (local) {
    case 0:
        switch (func_0210ced4()) {
        case 0:
        case 3:
            SaveMenu_LoadSlot(c);
            break;
        case 1:
            SaveMenu_WriteSlot(c);
            break;
        case 2:
            SaveMenu_RewriteSlotWithFlags(c);
            break;
        }
        break;
    case 4:
        func_0210dd04(c, 0x90ab);
        break;
    case 3:
        func_ov009_02134c7c(c, 0xcb8f);
        r = func_0210d460();
        if (r != 0 && r != 2) {
            func_0210dd04(c, r == 0x400 ? 0x90a7 : 0x90ab);
        }
        if (func_0210ced4() == 1) {
            SaveMenu_WriteSlot(c);
        }
        break;
    }
    SaveMenu_Shutdown(c);
    return data_ov009_02134e60;
}
