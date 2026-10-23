#include "types.h"
typedef struct { u16 v; u8 pad[30]; } E;
extern u8 data_0212e4e8[];
extern u16 data_0211a238[];
extern E data_0212e4ec[];
extern void func_02084898(void);
extern void func_02009594(void *, u32, u32);
extern void func_02084d38();
extern void func_02084bc0();
extern void func_020a97ac(void);
void func_0208492c(void)
{
    s32 i;
    func_02084898();
    func_02009594(data_0212e4e8, 0, 0x5e0);
    i = 0;
    goto cond;
body:
    data_0212e4ec[i].v = data_0211a238[i];
    i++;
cond:
    if (i < 0x2f) goto body;
    func_02084d38(0);
    func_02084bc0(8, 0);
    func_02084d38(1);
    func_02084bc0(8, 1);
    func_02084d38(9);
    func_02084bc0(8, 9);
    func_020a97ac();
}
