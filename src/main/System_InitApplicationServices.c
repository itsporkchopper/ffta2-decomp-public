extern void SoftReset_Init(void);
extern void Rand_Init(void);
extern void SaveData_ResetBlocksAndInitializeCounters(void);
extern void func_ov000_01ffaf78(void);
extern void ResourceHeap_InitDefaultLayout(void);
extern void func_020d0ca4(void);

void System_InitApplicationServices(void)
{
    SoftReset_Init();
    Rand_Init();
    SaveData_ResetBlocksAndInitializeCounters();
    func_ov000_01ffaf78();
    ResourceHeap_InitDefaultLayout();
    func_020d0ca4();
}
