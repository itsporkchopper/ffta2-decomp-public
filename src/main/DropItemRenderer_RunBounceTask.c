#include "types.h"
typedef struct { float x, y, z, w; } V4;
typedef struct { float x, y, z; } V3;
typedef struct { u8 pad[0x10]; s16 worldX, worldHeight, worldZ; u8 pad2[0x0e]; s32 scaleX, scaleY; u16 pad2c; u8 alpha; u8 pad2f; s32 animationTask; void *renderer; } S;
typedef struct { u8 pad[8]; S *instance; void (*wait)(s32); } O;
extern void Curve_EvaluatePointF32(V4 *out, V4 *pts, s32 n, float parameter);
extern void Sound_PlayBattleEffect(s32 soundId);
extern void DropItemRenderer_ReleaseInstance(void *renderer, S *instance);
void DropItemRenderer_RunBounceTask(O *task)
{
    S *instance = task->instance;
    V4 controlPoints[3];
    V4 point;
    float curveX, baseCurveHeight, curveZ;
    float parameter, scaleX, scaleY;
    s32 fadeAlpha;
    curveX = (float)instance->worldX / 100.0f;
    controlPoints[0].x = controlPoints[1].x = controlPoints[2].x = curveX;
    curveZ = (float)instance->worldZ / 100.0f;
    controlPoints[0].z = controlPoints[1].z = controlPoints[2].z = curveZ;
    baseCurveHeight = (float)instance->worldHeight / 100.0f;
    controlPoints[0].y = controlPoints[2].y = baseCurveHeight;
    controlPoints[1].y = 0.64f + baseCurveHeight;
    instance->scaleX = 0x1000;
    instance->scaleY = 0x1000;
    instance->alpha = 0x1f;
    Sound_PlayBattleEffect(0x25);
    parameter = 0.0f;
    for (;;) {
        if (parameter >= 2.0f) parameter = 2.0f;
        if (parameter < 0.5f) {
            instance->alpha = (s32)(31.0f * (0.5f + parameter));
        } else {
            instance->alpha = 0x1f;
        }
        if (parameter < 1.0f) {
            scaleX = 1.0f + 0.5f * parameter;
            scaleY = 1.0f + 1.5f * (1.0f - parameter);
        } else {
            scaleX = 1.0f + 0.5f * (2.0f - parameter);
            scaleY = 1.0f;
        }
        instance->scaleX = (s32)((scaleX > 0.0f) ? (0.5f + 4096.0f * scaleX) : (4096.0f * scaleX - 0.5f));
        instance->scaleY = (s32)((scaleY > 0.0f) ? (0.5f + 4096.0f * scaleY) : (4096.0f * scaleY - 0.5f));
        Curve_EvaluatePointF32(&point, controlPoints, 3, parameter);
        instance->worldX = (s32)(100.0f * point.x);
        instance->worldHeight = (s32)(100.0f * point.y);
        instance->worldZ = (s32)(100.0f * point.z);
        task->wait(1);
        if (parameter >= 2.0f) break;
        parameter += 0.1f;
    }
    task->wait(0x28);
    fadeAlpha = 0x1f;
w:
    if (instance->alpha != 0) {
        task->wait(1);
        fadeAlpha -= 2;
        if (fadeAlpha < 0) fadeAlpha = 0;
        instance->alpha = fadeAlpha;
        goto w;
    }
    instance->animationTask = 0;
    DropItemRenderer_ReleaseInstance(instance->renderer, instance);
}
