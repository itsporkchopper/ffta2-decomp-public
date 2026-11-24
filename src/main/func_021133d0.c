#include "types.h"

extern s32 data_02132e58;
extern s32 NameEntry_IsDone(void);
extern void Overlay_UnloadCurrent(void);

BOOL func_021133d0(void)
{
    if (NameEntry_IsDone() != 0) {
        if (data_02132e58 != 0) {
            Overlay_UnloadCurrent();
            data_02132e58 = 0;
        }
        return 1;
    }
    return 0;
}
