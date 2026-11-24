#include "types.h"
extern void FileEntry_Close(s32);
void UiResource_CloseRequestFile(s32 *o) {
    if (*o == 0) {
        return;
    }
    FileEntry_Close(*o);
    *o = 0;
}
