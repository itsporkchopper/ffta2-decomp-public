#include "types.h"
extern void SaveData_ClearBlocks(void);
extern void func_020a0c28(void);
extern void func_020bd3a0(u32);
extern void func_020bd3c0(u32);
extern void func_020bd3e0(u32);
extern void func_020bd400(u32);
void SaveData_ResetBlocksAndInitializeCounters(void)
{
    SaveData_ClearBlocks();
    func_020a0c28();
    func_020bd3a0(1);
    func_020bd3c0(1);
    func_020bd3e0(1);
    func_020bd400(1);
}
