#include "types.h"
typedef struct { u8 pad[8]; s32 st; } S;
typedef struct { u32 f0; } G;
typedef struct { u8 pad[0x36]; u8 f36; } D;
extern G *gEventScriptManagerControl;
extern D gEventScriptState;
extern void func_020a0670(s32);
extern s32 EventScript_PeekQueuedScript();
extern void func_02091044();
extern void func_02090fb8();
extern u32 EventScript_Start(u32);
extern u32 func_02091304();
extern void func_02091bd0();
extern void func_0209100c();
extern void EventScript_PopQueuedScript();
extern s32 func_0208a3c8();
extern void func_0208a378();
extern s32 EventScript_GetQueueCount();
extern s32 Scene_GetCurrentId();
extern s32 func_020d3b40();
extern void func_02091ba8();
extern void func_020894f8(s32);
extern void EventScript_ClearQueue();
extern void func_02093b84(s32);
extern void func_020894d8(u32);
extern void func_020894b8(s32);
extern s32 func_020917ec();

void EventScript_UpdateQueueTask(S *s)
{
    u32 r5;
    s32 r6;
    switch (s->st) {
    case 0:
        if (gEventScriptState.f36 != 1) return;
        func_020a0670(1);
        gEventScriptState.f36 = 2;
        s->st = 1;
        if (EventScript_PeekQueuedScript() != -1) return;
        func_02091044();
        return;
    case 1:
        func_02090fb8();
        gEventScriptManagerControl->f0 = EventScript_Start((u16)EventScript_PeekQueuedScript());
        gEventScriptState.f36 = 3;
        s->st = 3;
        return;
    case 2:
        break;
    case 3:
        if (gEventScriptManagerControl->f0 != 0) return;
        s->st = 4;
        gEventScriptState.f36 = 4;
        return;
    case 4:
        s->st = 5;
        return;
    case 5:
    {
    r5 = func_02091304();
    r6 = 0;
    func_02091bd0();
    func_0209100c();
    EventScript_PopQueuedScript();
    if (func_0208a3c8() != 0) {
        func_0208a378();
        s->st = 0;
        return;
    }
    if (EventScript_GetQueueCount() != 0) {
        if (Scene_GetCurrentId() == 4) {
            if (func_020d3b40() != 4) {
                r6 = 1;
            } else {
                func_02091ba8();
                func_020894f8(9);
            }
        } else {
            switch (r5) {
            default:
                EventScript_ClearQueue();
                r6 = 1;
                break;
            case 2:
            case 7:
                func_02091ba8();
                func_020894f8(9);
                break;
            }
        }
    } else {
        r6 = 1;
    }
    if (r6 != 0) {
        if (Scene_GetCurrentId() == 4) {
            if (func_020d3b40() == 4) func_02093b84(1);
        } else {
            switch (r5) {
            case 2:
                func_020894d8(r5);
                func_020a0670(0);
                if (func_020917ec() != 0) {
                    func_020a0670(1);
                    func_020894b8(7);
                    func_020894d8((u16)(r5 | 0x8000));
                }
                break;
            case 3: case 4: case 5: case 6: case 8: case 9: case 10:
                func_020a0670(1);
                func_020894b8(6);
                func_020894d8(r5);
                break;
            default:
                break;
            }
        }
    }
    s->st = 0;
    }
    }
}
