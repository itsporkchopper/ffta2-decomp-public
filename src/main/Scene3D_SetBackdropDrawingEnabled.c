#include "types.h"
typedef struct {
    u32 b0 : 5;
    u32 f5 : 1;
    u32 f6 : 1;
} Fl;
typedef struct {
    u8 p0[0x40];
    Fl f40;
} G;
extern G *data_021315e4;
void Scene3D_SetBackdropDrawingEnabled(u8 v)
{
    if (data_021315e4 == 0) {
        return;
    }
    data_021315e4->f40.f5 = v;
}
