extern void SoftReset_Init(void);
extern void func_0201eb38(void);
extern void func_0208338c(void);
extern void func_ov000_01ffaf78(void);
extern void ResourceHeap_InitDefaultLayout(void);
extern void func_020d0ca4(void);

void System_InitApplicationServices(void)
{
    SoftReset_Init();
    func_0201eb38();
    func_0208338c();
    func_ov000_01ffaf78();
    ResourceHeap_InitDefaultLayout();
    func_020d0ca4();
}
