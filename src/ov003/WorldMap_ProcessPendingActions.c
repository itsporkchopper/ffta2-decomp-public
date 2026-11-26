#include "types.h"

typedef struct P { u8 pad[0x9c]; u8 f0 : 1; } P;
typedef struct G { u8 pad0[0x8391]; s8 b8391; s8 b8392; s8 b8393; } G;
extern G *gWorldMap;
extern P *func_020e89a0(void);
extern u32 func_02100c70(void);
extern void WorldMap_FadeOutAndUnloadMusic(u32 *a, u32 b);
extern void WorldMap_LoadAndStartMusic(u32 *a, u32 b);
extern void WorldMap_SetMenuButtonVisible(u32 a);
extern void WorldMap_DestroyNodeLabel(u32 a);
extern void WorldMap_SetNodeInfoPanelVisible(u32 a);
extern void WorldMap_SetAreaInfoPanelVisible(u32 a);
extern void WorldMap_DestroyAreaLabel(void);
extern s32 func_02100d28(u32 *a);
extern u32 SaveData_GetByteVariable(u32 a);
extern u32 func_020ef450(void);
extern void WorldMap_UpdateCursorAreaInfo(void);
extern void SaveData_SetFlag(u32 a, u32 b);
extern s32 func_02091f4c(s32 a);
extern s32 func_020d3b40(void);
extern void EventScript_RequestQueueStart(void);
extern s32 EventScript_IsQueueActive(void);
extern void func_020cab04(u32 *a, u32 b);
extern void func_020caa84(u32 *a, u32 b);
extern void WorldMap_PlayFlaggedMusicAndEffect(u32 *a);
extern s32 func_02100c54(void);

u32 WorldMap_ProcessPendingActions(u32 *a, s32 b, s32 c)
{
    u32 ret = 0;
    s8 saved = gWorldMap->b8391;
    P *p;
    u32 r;
    s32 t;
    u32 bit;
    p = func_020e89a0();
    r = func_02100c70();
    if (r != 0) {
        bit = r & 1;
        if (bit != 0) WorldMap_FadeOutAndUnloadMusic(a, 0x1e);
        WorldMap_SetMenuButtonVisible(0);
        WorldMap_DestroyNodeLabel(1);
        gWorldMap->b8392 = 0;
        gWorldMap->b8391 = 0;
        WorldMap_SetNodeInfoPanelVisible(0);
        if (gWorldMap->b8393 != 0) {
            WorldMap_SetAreaInfoPanelVisible(0);
            WorldMap_DestroyAreaLabel();
        }
        WorldMap_SetMenuButtonVisible(0);
        if (func_02100d28(a) == 1) {
            if (bit != 0) WorldMap_LoadAndStartMusic(a, 0x26);
            WorldMap_SetMenuButtonVisible(1);
            gWorldMap->b8391 = saved;
            if (saved != 0) WorldMap_SetNodeInfoPanelVisible(1);
            WorldMap_SetMenuButtonVisible(1);
            if (p->f0 == 0) {
                if (SaveData_GetByteVariable(0xc3) == func_020ef450()) WorldMap_SetMenuButtonVisible(0);
            } else {
                if (SaveData_GetByteVariable(0xc3) != func_020ef450()) WorldMap_SetMenuButtonVisible(0);
            }
            if (gWorldMap->b8393 != 0) WorldMap_UpdateCursorAreaInfo();
        }
    }
    if (b != 0xc) {
        SaveData_SetFlag(0x2c, 0);
        c = func_02091f4c(b);
    }
    if (c > 0) {
        WorldMap_DestroyNodeLabel(1);
        gWorldMap->b8392 = 0;
        gWorldMap->b8391 = 0;
        WorldMap_SetNodeInfoPanelVisible(0);
        WorldMap_SetMenuButtonVisible(0);
        t = func_020d3b40();
        if (t == 4) goto four;
        if (t != 9) goto other;
        EventScript_RequestQueueStart();
        do { ((void (*)(u32))a[3])(1); } while (EventScript_IsQueueActive() != 0);
        func_020cab04(a, 1);
        func_020caa84(a, 9);
        goto after;
four:
        EventScript_RequestQueueStart();
        do { ((void (*)(u32))a[3])(1); } while (EventScript_IsQueueActive() != 0);
        t = func_020d3b40();
        if (t == 4) {
            ret = 1;
            goto after;
        }
other:
        WorldMap_PlayFlaggedMusicAndEffect(a);
        func_020cab04(a, 1);
        if (t != 3) SaveData_SetFlag(0x7c2, 1);
        func_020caa84(a, t);
after:
        if ((ret & 1) != 0) {
            if (func_02100c54() == 1) {
                WorldMap_FadeOutAndUnloadMusic(a, 0x1e);
                if (func_02100d28(a) == 1) WorldMap_LoadAndStartMusic(a, 0x26);
            }
        }
        gWorldMap->b8391 = saved;
        if (saved != 0) WorldMap_SetNodeInfoPanelVisible(1);
        WorldMap_SetMenuButtonVisible(1);
    }
    return ret;
}
