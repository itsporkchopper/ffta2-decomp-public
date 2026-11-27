#include "types.h"
#pragma opt_propagation off
extern const s16 gFxSinCosFirstQuadrantView[];
extern void G3_RotZ(s32 a, s32 b, s32 c);
extern s32 G3X_GetClipMtx(void *p);
extern void MTX_Copy44To43_(void *p, s32 q);
extern void Graphics_GetProjectionMatrixStorage(void);
extern void G3_LoadMtx44(void);
void Sprite_ApplyDrawTransform(s32 transformOut, s32 screenX, s32 screenY, s32 drawZ, s32 scaleX, s32 scaleY, u32 flags, u16 rotation)
{
    u32 clipMatrix[16];
    u16 adjustedRotation = rotation;
    s32 tableIndex;
    s32 cosineFx32;
    if (transformOut != 0) {
        *(vu32 *)0x4000440 = 0;
        *(vu32 *)0x4000454 = 0;
        *(vu32 *)0x4000440 = 2;
        *(vu32 *)0x4000444 = 0;
        *(vu32 *)0x4000454 = 0;
    }
    if (flags & 2) adjustedRotation = 0x10000 - rotation;
    if (flags & 4) adjustedRotation = 0x10000 - adjustedRotation;
    tableIndex = (adjustedRotation >> 4) * 2;
    *(vu32 *)0x4000470 = screenX;
    *(vu32 *)0x4000470 = screenY;
    *(vu32 *)0x4000470 = 0;
    cosineFx32 = gFxSinCosFirstQuadrantView[tableIndex + 1];
    G3_RotZ(gFxSinCosFirstQuadrantView[tableIndex], cosineFx32, 0);
    *(vu32 *)0x400046c = scaleX;
    *(vu32 *)0x400046c = scaleY;
    *(vu32 *)0x400046c = 0x80000;
    if (transformOut == 0) return;
    while (G3X_GetClipMtx(clipMatrix) != 0) {}
    MTX_Copy44To43_(clipMatrix, transformOut);
    *(vu32 *)0x4000448 = 1;
    *(vu32 *)0x4000440 = 0;
    Graphics_GetProjectionMatrixStorage();
    G3_LoadMtx44();
    *(vu32 *)0x4000440 = 2;
}
