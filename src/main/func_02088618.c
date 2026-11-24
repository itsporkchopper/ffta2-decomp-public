#include "types.h"

extern void func_020cae98(s32 a);
extern void MsgGroup_Unload(s32 a);
extern s32 func_0201f568(void);
extern void func_0204bce8(s32 a);
extern void func_020a2c4c(void);
extern void func_020a3cb8(void);
extern void func_020b1950(void);

void func_02088618(void)
{
    func_020cae98(0x14);
    func_020cae98(5);
    func_020cae98(0x15);
    func_020cae98(2);
    func_020cae98(3);
    MsgGroup_Unload(0x2f);
    MsgGroup_Unload(0x1e);
    MsgGroup_Unload(0x1f);
    if (func_0201f568() == 7) {
        func_0204bce8(0);
    }
    func_020a2c4c();
    func_020a3cb8();
    func_020b1950();
}
