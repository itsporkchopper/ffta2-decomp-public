#include "types.h"
extern u32 data_0211ed48;
extern u32 gSndMutex;
extern void OS_InitMutex(void *);
extern void SND_CommandInit(void);
extern void func_0200a528(void);
void func_02009db8(void) {
    if (data_0211ed48 != 0) return;
    data_0211ed48 = 1;
    OS_InitMutex(&gSndMutex);
    SND_CommandInit();
    func_0200a528();
}
