#include "menu_graphics_scene_task.h"
#include "types.h"

// linker-alias: gSceneTaskStackSizes gSceneTable 4 .bss
typedef struct {
    u32 taskEntryAddress;
    u32 taskStackSizeBytes;
    u32 thirdWord;
} SceneTaskRegistrationView;

typedef struct {
    u32 taskStackSizeBytes;
    u32 followingWords[2];
} SceneTaskStackSizeView;

SceneTaskRegistrationView gSceneTable[11];
extern SceneTaskStackSizeView gSceneTaskStackSizes[];
extern u16 gSceneSubmode;
extern u16 gRequestedSceneId;
extern u16 gCurrentSceneId;
extern u16 gPreviousSceneState[2];

#pragma push
#pragma opt_propagation off

typedef struct {
    u32 pad;
    u16 sceneId;
} SceneTransitionRecordPrefixView;
typedef struct {
    u8 pad[8];
    u32 state;
} SceneUpdateTaskStatePrefixView;

extern u32 gSceneDefaultRecordInitializationFlag;
extern u8 gSceneDefaultRecordStorage[];
extern SceneTransitionRecordPrefixView *gSceneCurrentRecordPointerStorage;

extern void MI_CpuFill8(u8 *destination, u32 fillValue, u32 byteCount);
extern void SoftReset_ClearInhibit(u32 inhibitBitIndex);
extern void Task_KillById(u32 taskId);

void Scene_UpdateTask(SceneUpdateTaskStatePrefixView *self)
{
    SceneTaskRegistrationView *sceneTaskRecord;
    u32 zeroValue;
    switch (self->state) {
    case 0:
        zeroValue = 0;
        gSceneDefaultRecordInitializationFlag = zeroValue + 1;
        gSceneCurrentRecordPointerStorage = (SceneTransitionRecordPrefixView *)gSceneDefaultRecordStorage;
        MI_CpuFill8(gSceneDefaultRecordStorage, zeroValue, 8);
        gSceneCurrentRecordPointerStorage->sceneId = 1;
        self->state = 1;
        return;
    case 1:
        if (gSceneCurrentRecordPointerStorage->sceneId == 1) {
            zeroValue = 0;
        gSceneDefaultRecordInitializationFlag = zeroValue + 1;
            gSceneCurrentRecordPointerStorage = (SceneTransitionRecordPrefixView *)gSceneDefaultRecordStorage;
            MI_CpuFill8(gSceneDefaultRecordStorage, zeroValue, 8);
            gSceneCurrentRecordPointerStorage->sceneId = 1;
        }
        gCurrentSceneId = gSceneCurrentRecordPointerStorage->sceneId;
        if (gSceneCurrentRecordPointerStorage->sceneId == 9) {
            SoftReset_ClearInhibit(0);
        }
        sceneTaskRecord = &gSceneTable[gCurrentSceneId];
        Task_Create(0, sceneTaskRecord->taskEntryAddress, sceneTaskRecord->taskStackSizeBytes, 0x80);
        gRequestedSceneId = 0xffff;
        self->state = 3;
        return;
    case 3:
        if (gRequestedSceneId == 0xffff) {
            return;
        }
        if (!(gRequestedSceneId & 0x8000)) {
            return;
        }
        *(vu32 *)0x04000540 = 1;
        Task_KillById(0x80);
        gRequestedSceneId = gRequestedSceneId & 0x7fff;
        gSceneCurrentRecordPointerStorage->sceneId = gRequestedSceneId;
        self->state = 1;
        return;
    }
}
#pragma pop

void Scene_RegisterTask(u32 n, u32 taskEntryAddress, u32 taskStackSizeBytes)
{
    gSceneTable[n].taskEntryAddress = taskEntryAddress;
    gSceneTaskStackSizes[n].taskStackSizeBytes = taskStackSizeBytes;
}

extern void Scene_NoopTask(void);
extern void Setup_RunScene(void);
extern void EventScript_RunScene(void);
extern void PartyMenu_RunSceneTask(void);
extern void Setup_RunPostInitialEventSceneTask(u8 *task);
extern void StaffRoll_RunScene(u8 *task);
extern void WorldMap_RunScene(void);
extern void Auction_RunScene(void);
extern void WorldMapMini_RunScene(void);
extern void SaveMenu_RunScene(void);
extern void Title_RunScene(void);
extern void Scene_UpdateFadesAndPlayTimeTask(void);
extern void Sound_UpdateTask(void);
extern void System_InitializeBackupAndCartridgeState(void);


void Scene_InitTasks(void)
{
    Scene_RegisterTask(0, (u32)Scene_NoopTask, 0);
    Scene_RegisterTask(1, (u32)Setup_RunScene, 0);
    Scene_RegisterTask(2, (u32)EventScript_RunScene, 0);
    Scene_RegisterTask(3, (u32)PartyMenu_RunSceneTask, 0);
    Scene_RegisterTask(7, (u32)Setup_RunPostInitialEventSceneTask, 0);
    Scene_RegisterTask(10, (u32)StaffRoll_RunScene, 0);
    Scene_RegisterTask(4, (u32)WorldMap_RunScene, 0x2000);
    Scene_RegisterTask(5, (u32)Auction_RunScene, 0x2000);
    Scene_RegisterTask(6, (u32)WorldMapMini_RunScene, 0x2000);
    Scene_RegisterTask(8, (u32)SaveMenu_RunScene, 0x2000);
    Scene_RegisterTask(9, (u32)Title_RunScene, 0x2000);
    System_InitializeBackupAndCartridgeState();
    Task_Create(0, (u32)Scene_UpdateTask, 0, 1);
    Task_Create(0, (u32)Scene_UpdateFadesAndPlayTimeTask, 0, 0x401);
    Task_Create(0, (u32)Sound_UpdateTask, 0, 0x403);
    Task_Create(0, (u32)MenuGraphics_RunSceneTaskDispatcher, 0x1000, 0xa4);
}

extern void MenuGraphics_PrepareSceneTaskChange(u32 sceneId);

void Scene_RequestChange(u32 a)
{
    u16 x = gCurrentSceneId;
    u16 y = gSceneSubmode;
    gPreviousSceneState[0] = x;
    gPreviousSceneState[1] = y;
    gRequestedSceneId = a | 0x8000;
    MenuGraphics_PrepareSceneTaskChange(a);
}

u16 Scene_GetCurrentId(void)
{
    return gCurrentSceneId;
}

u16 *Scene_GetPreviousState(void)
{
    return gPreviousSceneState;
}

void Scene_SetSubmode(u16 submode)
{
    gSceneSubmode = submode;
}

u16 Scene_GetSubmode(void)
{
    return gSceneSubmode;
}

void Scene_SetTableEntryThirdWord(u32 n, u32 thirdWord)
{
    SceneTaskRegistrationView *sceneTaskRegistration = &gSceneTable[n];
    sceneTaskRegistration->thirdWord = thirdWord;
}
