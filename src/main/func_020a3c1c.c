#include "types.h"
extern void FileEntry_Close(s32);
void func_020a3c1c(s32 *o) {
    if (*o == 0) {
        return;
    }
    FileEntry_Close(*o);
    *o = 0;
}
