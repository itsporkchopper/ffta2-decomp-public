#include "types.h"
typedef struct { u32 pad : 9; s32 t : 1; u32 f : 1; } B;
extern s32 Scene_HasRuntimeTasks(void);
extern void func_020977d0(void);
extern void func_02088680(void);
extern B *func_020bca7c(void);
extern s32 func_0209196c(void);
extern void func_02093bb8(void);
extern void func_02089534(void);
extern void func_020919bc(u32);
extern void func_02091984(u32);
extern void func_020917fc(u32);
extern void func_0209181c(u32);
extern void func_020917dc(u32);
extern void Scene_GetSubmode(void);
extern void Scene_StartRuntimeTasks(void);
extern void func_02091b40(u32);
extern void func_0209176c(u32);
s32 func_0209ceb0(void *o, u8 *p)
{
    if (Scene_HasRuntimeTasks() != 0) {
        func_020977d0();
        func_02088680();
        return 0x10;
    }
    if (func_020bca7c()->t == 0) {
        s32 v = p[2] != 0;
        func_020bca7c()->f = v;
    }
    if (func_020bca7c()->t == 0) {
        if (func_0209196c() == 0) func_020977d0();
        func_02093bb8();
        func_02089534();
    }
    func_020919bc(0);
    func_02091984(0);
    func_020917fc(0);
    func_0209181c(0);
    func_020917dc(0);
    Scene_GetSubmode();
    Scene_StartRuntimeTasks();
    func_02091b40(0xffff);
    func_0209176c(0);
    return 0x19;
}
