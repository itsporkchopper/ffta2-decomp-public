#include "types.h"
typedef struct { s32 f0; s32 f4; u8 f8; u8 f9; u8 fa; u8 fb; u8 fc; u8 fd; u8 fe; u8 ff; s32 f10; s32 f14; } O;
extern void UiResource_CloseRequestFile(O *);
void UiResource_ReleaseLoadRequest(O *o) {
    if (o == 0) {
        return;
    }
    UiResource_CloseRequestFile(o);
    o->f14 = 0;
    o->f8 = 0;
    o->fa = 0;
    o->ff = 0;
    o->fe = 0;
    o->fd = 0;
    o->fc = 0;
    o->f10 = 0;
}
