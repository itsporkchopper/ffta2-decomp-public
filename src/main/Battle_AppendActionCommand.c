#include "types.h"
extern u32 List_Append(u32 head, u32 node);
void Battle_AppendActionCommand(u8 *self, u32 node)
{
    *(u32 *)(self + 0xc92c) = List_Append(*(u32 *)(self + 0xc92c), node);
}
