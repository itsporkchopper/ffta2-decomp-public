#include "types.h"

extern u8 data_021277e5;
extern u8 data_021277e7;
extern u8 data_021277f0[];
extern u8 data_021277e4;
extern u8 data_02127838[];
extern u8 data_02127cf8[];
extern u32 data_021277b4;
extern u32 data_021277b0;
extern u32 data_021277ac;
extern u32 data_02127764;

extern void FS_InitFile(u8 *p);
extern void func_020207d0(void);
extern void func_02020760(void);
extern void OS_CreateThread(u8 *a, void (*f)(void), u32 c, u8 *d, u32 e, u32 g);
extern void OS_WakeupThreadDirect(u8 *p);

void func_02020818(void)
{
    data_021277e5 = 0;
    data_021277e7 = 0;
    FS_InitFile(data_021277f0);
    func_020207d0();
    data_021277e4 = 0;
    OS_CreateThread(data_02127838, func_02020760, 0, data_02127cf8, 0x400, 0xf);
    OS_WakeupThreadDirect(data_02127838);
    data_021277b4 = 0x1360f0;
    data_021277b0 = 0x1360f0;
    data_021277ac = 0;
    data_02127764 = 1;
}
