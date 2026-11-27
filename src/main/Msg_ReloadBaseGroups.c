#include "types.h"
extern void Msg_LoadLocalizedArchiveIndex(void);
extern void MsgGroup_Unload();
extern void MsgGroup_LoadBlocking();
void Msg_ReloadBaseGroups(void)
{
    Msg_LoadLocalizedArchiveIndex();
    MsgGroup_Unload(0);
    MsgGroup_Unload(1);
    MsgGroup_Unload(9);
    MsgGroup_LoadBlocking(8, 0);
    MsgGroup_LoadBlocking(8, 1);
    MsgGroup_LoadBlocking(8, 9);
}
