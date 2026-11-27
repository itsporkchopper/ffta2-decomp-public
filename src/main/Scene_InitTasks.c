#include "types.h"

extern void Scene_NoopTask(void);
extern void Setup_RunScene(void);
extern void EventScript_RunScene(void);
extern void PartyMenu_RunSceneTask(void);
extern void Setup_RunPostInitialEventSceneTask(void);
extern void StaffRoll_RunScene(void);
extern void WorldMap_RunScene(void);
extern void Auction_RunScene(void);
extern void WorldMapMini_RunScene(void);
extern void SaveMenu_RunScene(void);
extern void Title_RunScene(void);
extern void Scene_UpdateTask(void);
extern void Scene_UpdateFadesAndPlayTimeTask(void);
extern void Sound_UpdateTask(void);
extern void MenuGraphics_RunSceneTaskDispatcher(void);
extern void System_InitializeBackupAndCartridgeState(void);

extern void Scene_RegisterTask(u32 n, void (*f)(void), u32 b);
extern void Task_Create(u32 a, void (*f)(void), u32 b, u32 c);

void Scene_InitTasks(void)
{
    Scene_RegisterTask(0, Scene_NoopTask, 0);
    Scene_RegisterTask(1, Setup_RunScene, 0);
    Scene_RegisterTask(2, EventScript_RunScene, 0);
    Scene_RegisterTask(3, PartyMenu_RunSceneTask, 0);
    Scene_RegisterTask(7, Setup_RunPostInitialEventSceneTask, 0);
    Scene_RegisterTask(10, StaffRoll_RunScene, 0);
    Scene_RegisterTask(4, WorldMap_RunScene, 0x2000);
    Scene_RegisterTask(5, Auction_RunScene, 0x2000);
    Scene_RegisterTask(6, WorldMapMini_RunScene, 0x2000);
    Scene_RegisterTask(8, SaveMenu_RunScene, 0x2000);
    Scene_RegisterTask(9, Title_RunScene, 0x2000);
    System_InitializeBackupAndCartridgeState();
    Task_Create(0, Scene_UpdateTask, 0, 1);
    Task_Create(0, Scene_UpdateFadesAndPlayTimeTask, 0, 0x401);
    Task_Create(0, Sound_UpdateTask, 0, 0x403);
    Task_Create(0, MenuGraphics_RunSceneTaskDispatcher, 0x1000, 0xa4);
}
