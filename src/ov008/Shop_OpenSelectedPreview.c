#include "types.h"

typedef struct { u8 pad[0x30]; } S30;

extern u8 *gShop;
extern void Shop_ResetSubDisplayPreviewState(void);
extern void func_ov008_02137b08(u32 v);
extern void Task_Create(u32 a, void *f, u32 b, u32 c);
extern void Shop_RunSubDisplayPreviewTask(void);

void Shop_OpenSelectedPreview(void)
{
    Shop_ResetSubDisplayPreviewState();
    func_ov008_02137b08(*(u16 *)((u8 *)&((S30 *)(gShop + 0x334))[gShop[0x1715]]));
    Task_Create(3, Shop_RunSubDisplayPreviewTask, 0x1000, 0xbc);
}
