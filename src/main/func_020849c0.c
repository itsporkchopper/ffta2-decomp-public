#include "types.h"
extern void func_02084898(void);
extern void MsgGroup_Unload();
extern void func_02084bc0();
void func_020849c0(void)
{
    func_02084898();
    MsgGroup_Unload(0);
    MsgGroup_Unload(1);
    MsgGroup_Unload(9);
    func_02084bc0(8, 0);
    func_02084bc0(8, 1);
    func_02084bc0(8, 9);
}
