#include "types.h"
extern void MenuWidget_AssignMessageImageOrderIfAbsent(u32);
extern void MenuWidget_SetMessageImageFlag(u32);
void MenuWidget_AssignMessageImageOrderIfAbsentAndSetFlag(u32 x)
{
    MenuWidget_AssignMessageImageOrderIfAbsent(x);
    MenuWidget_SetMessageImageFlag(x);
}
