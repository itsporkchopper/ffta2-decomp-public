#include "types.h"

extern u8 gFileEntryBackupActivityMarkerAnchor;

void FileEntry_SetBackupActivityMarker(u8 backupActivityMarker)
{
    gFileEntryBackupActivityMarkerAnchor = backupActivityMarker;
}
