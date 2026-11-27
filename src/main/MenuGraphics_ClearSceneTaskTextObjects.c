#include "types.h"
typedef struct { u32 f0, f4, f8, fc, f10, f14; } G;
extern G data_021318ec;
extern char data_0211e2d4[], data_0211e2e0[], data_0211e2dc[], data_0211e2d8[];
extern void Obj_DestroyById(void *);
void MenuGraphics_ClearSceneTaskTextObjects(void)
{
    data_021318ec.f10 = 1;
    data_021318ec.fc = 0;
    Obj_DestroyById(data_0211e2d4);
    Obj_DestroyById(data_0211e2e0);
    Obj_DestroyById(data_0211e2dc);
    Obj_DestroyById(data_0211e2d8);
}
