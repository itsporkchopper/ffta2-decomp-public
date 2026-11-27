#include "types.h"

typedef struct {
    u8 pad[0x110];
    u8 mat[0x30];
} TitleEffectMatrixAccess;

typedef struct {
    u32 pad[3];
    void (*callback)(int);
} TitleSceneCallbackAccess;

extern TitleEffectMatrixAccess *gTitle;
extern s32 Title_CreateEffectInstanceHandle(u8 a, void *b, u32 c);
extern void EfxCommon_TryStartSequence(s32 a, u8 b);
extern void MTX_Identity43_(void *);
extern void MTX_TransApply43(void *, void *, s32, s32, s32);
extern void MTX_ScaleApply43(void *, void *, s32, s32, s32);
extern s32 Efx_IsHandleSequenceActive(s32 a, u32 b);

s32 Title_StartEffectSequenceAndWait(TitleSceneCallbackAccess *scene, u32 handleSelector, u32 sequenceIndex, s32 countdown)
{
    s32 effectHandle = Title_CreateEffectInstanceHandle(handleSelector, gTitle->mat, 0);
    EfxCommon_TryStartSequence(effectHandle, sequenceIndex);
    for (;;) {
        MTX_Identity43_(gTitle->mat);
        MTX_TransApply43(gTitle->mat, gTitle->mat, 0, 0, -100);
        MTX_ScaleApply43(gTitle->mat, gTitle->mat, 0x1000, 0x1000, 0x1000);
        if (Efx_IsHandleSequenceActive(effectHandle, sequenceIndex) == 0) break;
        scene->callback(1);
        if (countdown == 0) continue;
        if (--countdown == 0) break;
    }
    return effectHandle;
}
