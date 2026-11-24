#include "types.h"
extern s32 FileEntry_IsDone(s32);
s32 UiResource_IsRequestFileDone(s32 *o) {
    if (o == 0 || *o == 0) {
        return 1;
    }
    return FileEntry_IsDone(*o);
}
