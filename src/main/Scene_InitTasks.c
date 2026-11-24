#include "types.h"

extern void func_0201f1d4(void);
extern void func_020da84c(void);
extern void func_02088db0(void);
extern void func_0208a94c(void);
extern void func_021132ac(void);
extern void func_021146e4(void);
extern void func_020cab40(void);
extern void func_020e883c(void);
extern void func_020f64b0(void);
extern void SaveMenu_RunScene(void);
extern void func_021129c8(void);
extern void Scene_UpdateTask(void);
extern void func_0201f1e4(void);
extern void Sound_UpdateTask(void);
extern void func_021011b8(void);
extern void func_0201e4dc(void);

extern void Scene_RegisterTask(u32 n, void (*f)(void), u32 b);
extern void Task_Create(u32 a, void (*f)(void), u32 b, u32 c);

void Scene_InitTasks(void)
{
    Scene_RegisterTask(0, func_0201f1d4, 0);
    Scene_RegisterTask(1, func_020da84c, 0);
    Scene_RegisterTask(2, func_02088db0, 0);
    Scene_RegisterTask(3, func_0208a94c, 0);
    Scene_RegisterTask(7, func_021132ac, 0);
    Scene_RegisterTask(10, func_021146e4, 0);
    Scene_RegisterTask(4, func_020cab40, 0x2000);
    Scene_RegisterTask(5, func_020e883c, 0x2000);
    Scene_RegisterTask(6, func_020f64b0, 0x2000);
    Scene_RegisterTask(8, SaveMenu_RunScene, 0x2000);
    Scene_RegisterTask(9, func_021129c8, 0x2000);
    func_0201e4dc();
    Task_Create(0, Scene_UpdateTask, 0, 1);
    Task_Create(0, func_0201f1e4, 0, 0x401);
    Task_Create(0, Sound_UpdateTask, 0, 0x403);
    Task_Create(0, func_021011b8, 0x1000, 0xa4);
}
