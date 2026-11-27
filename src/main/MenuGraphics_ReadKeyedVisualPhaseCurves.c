#include "types.h"

typedef struct S { u32 pad[7]; u8 a[0x10]; } S;
extern u8 *func_020e7230(u8 *src, void *e);

void MenuGraphics_ReadKeyedVisualPhaseCurves(u8 *src, u8 *s, s32 i)
{
    src = func_020e7230(src, s + 0x1c + i * 16);
    src = func_020e7230(src, s + 0x4c + i * 16);
    func_020e7230(src, s + 0x7c + i * 16);
}
