#include "types.h"

typedef struct {
    s8 f0;
    u8 pad1[3];
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u32 f14;
    u32 pad18;
    u32 f1c;
    u32 f20;
} S;

extern S data_021219c0;
extern u8 data_021219d0[];
extern u8 data_021219dc[];
extern void SND_Init(void);
extern void PM_PrependPreSleepCallback(void *p);
extern void PM_AppendPostSleepCallback(void *p);
extern void func_0201b370(void);
extern void func_0201bd9c(void);
extern void func_0201b588(void);
extern void func_0201b2c0(void);
extern void func_0201b2f8(void);

void func_0201b1fc(void)
{
    if (data_021219c0.fc != 0) {
        return;
    }
    data_021219c0.fc = 1;
    SND_Init();
    data_021219c0.f10 = (u32)func_0201b2c0;
    data_021219c0.f14 = 0;
    data_021219c0.f1c = (u32)func_0201b2f8;
    data_021219c0.f20 = 0;
    PM_PrependPreSleepCallback(data_021219d0);
    PM_AppendPostSleepCallback(data_021219dc);
    func_0201b370();
    func_0201bd9c();
    func_0201b588();
    data_021219c0.f0 = -1;
    data_021219c0.f4 = 1;
}
