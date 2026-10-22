#include "types.h"

typedef struct { u8 pad[0x30]; } S30;

extern u8 *data_ov008_02139b40;
extern void func_ov008_0213763c(void);
extern void func_ov008_02137b08(u32 v);
extern void func_0201db30(u32 a, void *f, u32 b, u32 c);
extern void func_ov008_021389e8(void);

void func_ov008_02138c64(void)
{
    func_ov008_0213763c();
    func_ov008_02137b08(*(u16 *)((u8 *)&((S30 *)(data_ov008_02139b40 + 0x334))[data_ov008_02139b40[0x1715]]));
    func_0201db30(3, func_ov008_021389e8, 0x1000, 0xbc);
}
