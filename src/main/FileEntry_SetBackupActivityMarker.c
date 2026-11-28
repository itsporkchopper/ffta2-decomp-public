#include "types.h"

extern u8 data_021276f8;

void FileEntry_SetBackupActivityMarker(u8 v)
{
    data_021276f8 = v;
}
