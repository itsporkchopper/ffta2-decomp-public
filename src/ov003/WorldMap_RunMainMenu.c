#include "types.h"

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    s16 h14;
    s16 h16;
    u8 pad18[2];
    u8 b1a;
    u8 b1b;
    u8 pad1c[4];
    u32 f20;
    u32 f24;
    u8 pad28[0x10];
    u8 b38;
    u8 pad39[0xf];
    u32 f48 : 1;
} S;

typedef struct {
    u8 cnt;
    u8 pad[3];
    u32 arr[0x101];
    u16 h0, h1, h2;
} Z;

typedef struct {
    void *pad[3];
    void (*wait)(s32);
} Self;

extern u8 *gWorldMap;
extern s8 gWorldMapMainMenuChoiceIndexStorage;
extern s8 gWorldMapMainMenuResumeState;

extern void MI_CpuFill8(void *, u32, u32);
extern void Msg_GetString(u32, void *, void *);
extern void *Obj_CreateListWindow(void *, void *);
extern s32 func_0201d61c(void);
extern u32 EventScript_GetSavedEventState(void);
extern void *Obj_FindItemIndexById(void *, u32);
extern void Obj_DisableChoiceById(void *, void *);
extern void Obj_RequestOpenById(void *);
extern s32 Obj_GetStateById(void *);
extern s32 SaveData_GetByteVariable(s32);
extern void WorldMap_ReleaseListedEffects(void);
extern void WorldMap_CreateEffectList(void);
extern void WorldMap_RunScreenFade(void *, s32);
extern void Obj_SetCurrentById(void *);
extern void Obj_ClearCurrentById(void *);
extern s32 Obj_GetChoiceIndexById(void *);
extern s32 Obj_GetSelectedItemById(void *);
extern void Obj_CloseAndDestroy(void *, void *, s32);
extern void func_0201f578(s32, s32);
extern s32 EventScript_QueueSceneEntry(s32);
extern void WorldMap_ExitAndRequestScene(void *, s32);

s32 WorldMap_RunMainMenu(Self *self)
{
    S s;
    Z *z;
    void *h;
    s32 r7;
    s32 r6;
    s32 r4;

    z = (Z *)(gWorldMap + 0x88b4);
    MI_CpuFill8(&s, 0, 0x4c);
    s.f24 = 0;
    s.f0 = 0;
    s.f4 = 1;
    s.f8 = 3;
    s.f10 = 1;
    s.h14 = -4;
    s.h16 = 4;
    s.b1a = 0;
    s.fc = 1;
    s.f20 = 7;
    s.b38 = 0x48;
    if (gWorldMapMainMenuResumeState == 2) {
        s.f48 = 1;
    }
    MI_CpuFill8(z, 0, 0x510);
    s.b1b = gWorldMapMainMenuChoiceIndexStorage;
    z->h0 = 0;
    Msg_GetString(0x2342, &z->arr[0], (u8 *)z->arr + 0x400);
    z->h1 = 1;
    Msg_GetString(0x2343, (u8 *)z->arr + 4, (u8 *)z->arr + 0x400);
    z->h2 = 2;
    Msg_GetString(0x2344, (u8 *)z->arr + 8, (u8 *)z->arr + 0x400);
    s.b1a = 3;
    z->cnt = s.b1a;
    h = Obj_CreateListWindow(&s, z);
    if (func_0201d61c() != 0) {
        Obj_DisableChoiceById(h, Obj_FindItemIndexById(h, 1));
    }
    if (EventScript_GetSavedEventState() < 0x46) {
        Obj_DisableChoiceById(h, Obj_FindItemIndexById(h, 0));
        Obj_FindItemIndexById(h, 1);
        Obj_DisableChoiceById(h, (void *)1);
    }
    Obj_RequestOpenById(h);
    r4 = 1;
    for (;;) {
        if (Obj_GetStateById(h) == 2) break;
        self->wait(r4);
    }
    if (gWorldMapMainMenuResumeState != 0) {
        if (SaveData_GetByteVariable(0x14) == 0) {
            WorldMap_ReleaseListedEffects();
            WorldMap_CreateEffectList();
        }
        WorldMap_RunScreenFade(self, 0);
        gWorldMapMainMenuResumeState = 0;
    }
    Obj_SetCurrentById(h);
    r7 = 0;
    r4 = 1;
    for (;;) {
        if (Obj_GetStateById(h) == 7) {
            r7 = 1;
            break;
        }
        if (Obj_GetStateById(h) == 9) break;
        self->wait(r4);
    }
    Obj_ClearCurrentById(h);
    r6 = Obj_GetChoiceIndexById(h);
    r4 = Obj_GetSelectedItemById(h);
    Obj_CloseAndDestroy(self, &h, 0);
    gWorldMapMainMenuChoiceIndexStorage = r6;
    if (r7 != 0) {
        switch (r4) {
        case 0:
            WorldMap_RunScreenFade(self, 1);
            gWorldMapMainMenuResumeState = 2;
            func_0201f578(4, 6);
            WorldMap_ExitAndRequestScene(self, EventScript_QueueSceneEntry(0xa));
            break;
        case 1:
            WorldMap_RunScreenFade(self, 0x21);
            gWorldMapMainMenuResumeState = 2;
            func_0201f578(4, 5);
            WorldMap_ExitAndRequestScene(self, EventScript_QueueSceneEntry(6));
            break;
        case 2:
            gWorldMapMainMenuResumeState = 1;
            return 1;
        }
    }
    return 0;
}
