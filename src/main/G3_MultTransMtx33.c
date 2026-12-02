#include "types.h"

extern void MI_Copy36B(void *, vu32 *);

void G3_MultTransMtx33(void *matrix, u32 *translationVector)
{
    vu32 *r = (vu32 *)0x4000400;
    *r = 0x19;
    MI_Copy36B(matrix, r);
    *(vu32 *)0x4000400 = translationVector[0];
    *(vu32 *)0x4000400 = translationVector[1];
    *(vu32 *)0x4000400 = translationVector[2];
}
