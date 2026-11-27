#include "types.h"
extern s32 data_0212ef14;
extern s32 List_Remove();
void Battle_RemoveTileSearchRequestFromQueue(s32 a)
{
    if (data_0212ef14 == 0) return;
    data_0212ef14 = List_Remove(data_0212ef14, a);
}
