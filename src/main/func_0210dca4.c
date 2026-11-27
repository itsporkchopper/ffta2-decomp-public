#include "types.h"

extern void SoftReset_SetInhibit(u32 a);
extern void func_0201f698(u32 a);
extern void SaveData_PausePlayTime(void);
extern void SaveData_ResumePlayTime(void);
extern void SoftReset_ClearInhibit(u32 a);
extern void func_0210cf14(u32 a);
extern u32 func_0210db3c(u32 a, void *p);
extern void func_0210da34(void *p);

u32 func_0210dca4(u32 a)
{
    u32 r;
    u32 t;
    SoftReset_SetInhibit(1);
    func_0201f698(1);
    SaveData_PausePlayTime();
    r = func_0210db3c(a, &t);
    func_0210da34(&t);
    SaveData_ResumePlayTime();
    func_0201f698(0);
    SoftReset_ClearInhibit(1);
    func_0210cf14(0);
    return r;
}
