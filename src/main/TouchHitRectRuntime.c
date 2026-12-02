#include "pad.h"
#include "touch_state.h"

typedef struct {
    s32 x0, y0, x1, y1;
} HitRectBounds;

typedef struct {
    s32 x0, y0, x1, y1;
    s32 flags;
} HitRect;

typedef struct {
    HitRect rects[16];
    s16 count;
    u8 enabled;
    u8 pad143;
} HitRectSet;

/* .bss is laid out in reverse definition order: registry, indexed storage, touch state. */
TouchState gTouch;
HitRectSet gHitRectsIndexedStorage[2];
void *gHitRectRegistry[8];

extern void MI_CpuFill8(void *, s32, s32);
extern u32 Touch_GetFlags(void);

s32 Touch_GetPos(u8 *touchXOut, u8 *touchYOut)
{
    TouchState *touchState = &gTouch;
    if (touchState->enabled == 0) return 0;
    if (Touch_GetFlags() == 0) {
        *touchXOut = 0;
        *touchYOut = 0;
        return 0;
    }
    *touchXOut = touchState->currentX;
    *touchYOut = touchState->currentY;
    return 1;
}

u32 Touch_GetFlags(void)
{
    if (gTouch.enabled == 0) return 0;
    if (Pad_GetHeld() != 0) return 0;
    return gTouch.flags;
}

void Touch_SetFlags(s32 touchFlags)
{

    if (gTouch.enabled == 0) return;
    gTouch.flags = touchFlags;
    if (touchFlags == 0) gTouch.ignoreUntilRelease = 1;
}

void Touch_ClearFlags(void)
{
    Touch_SetFlags(0);
}

void Touch_SuppressRelease(void)
{

    if (gTouch.enabled == 0) return;
    gTouch.flags = 0;
    gTouch.suppressRelease = 1;
}

void Touch_Disable(void)
{
    gTouch.enabled = 0;
}

extern void TP_Init(void);
extern s32 TP_GetUserInfo(void *);
extern void OS_Terminate(void);
extern void TP_SetCalibrateParam(void *);

void Touch_Init(void)
{
    u32 calibrationParameters[2];
    MI_CpuFill8(&gTouch, 0, 0x18);
    gTouch.enabled = 1;
    gTouch.sampleTouch = 0;
    gTouch.sampleValidity = 0;
    TP_Init();
    if (TP_GetUserInfo(calibrationParameters) == 0) {
        OS_Terminate();
    }
    TP_SetCalibrateParam(calibrationParameters);
}

extern void TP_RequestSamplingAsync(void);
extern s32 TP_WaitRawResult(void *);
extern void TP_GetCalibratedPoint(void *, void *);

void Touch_Update(void)
{
    TouchState *touchState = &gTouch;
    u16 rawSample[4];
    if (touchState->enabled == 0) return;
    touchState->flags = 0;
    do {
        TP_RequestSamplingAsync();
    } while (TP_WaitRawResult(rawSample) != 0);
    TP_GetCalibratedPoint(touchState, rawSample);
    if (rawSample[2] == 1 && rawSample[3] == 0) {
        if (touchState->sampleX > 0x100 || touchState->sampleY > 0xc0) return;
        if (touchState->ignoreUntilRelease != 0) return;
        touchState->flags = (touchState->flags | 1) & ~8;
        if (touchState->contactState == 0) {
            touchState->flags |= 0xc;
            touchState->pressX = touchState->sampleX;
            touchState->pressY = touchState->sampleY;
            touchState->currentX = touchState->sampleX;
            touchState->currentY = touchState->sampleY;
            touchState->contactState = 1;
            touchState->repeatCountdown = 0x10;
            return;
        }
        touchState->currentX = touchState->sampleX;
        touchState->currentY = touchState->sampleY;
        if (touchState->repeatCountdown > 0) touchState->repeatCountdown--;
        touchState->contactState = 2;
        if (touchState->repeatCountdown != 0) return;
        touchState->flags |= 8;
        touchState->repeatCountdown = 4;
        return;
    }
    if (touchState->contactState != 0 && touchState->ignoreUntilRelease == 0) {
        touchState->flags = 2;
        if (touchState->suppressRelease != 0) {
            touchState->flags &= ~2;
            touchState->suppressRelease = 0;
        }
    }
    touchState->ignoreUntilRelease = 0;
    touchState->repeatCountdown = 0;
    touchState->contactState = 0;
    touchState->sampleX = 0;
    touchState->sampleY = 0;
    touchState->sampleTouch = 0;
    touchState->sampleValidity = 0;
}

extern void HitRects_Init(HitRectSet *hitRects);

#pragma opt_propagation off
#pragma opt_common_subs off
void *HitRects_InitIndexedStorage(s32 n)
{
    u8 *b = (u8 *)gHitRectsIndexedStorage;
    s32 o = n * 0x144;
    HitRects_Init((HitRectSet *)(b + o));
    return b + o;
}
#pragma opt_common_subs reset
#pragma opt_propagation reset

void HitRects_Init(HitRectSet *hitRects)
{
    MI_CpuFill8(hitRects, 0, sizeof(HitRectSet));
    hitRects->enabled = 1;
}

void HitRects_SetEnabled(HitRectSet *hitRects, u8 enabled)
{
    hitRects->enabled = enabled & 1;
}

void HitRects_Add(HitRectSet *w, HitRectBounds *q, u32 fl)
{
    s16 i = w->count;
    HitRect *e;
    if (i >= 16) return;
    e = &w->rects[i];
    *(HitRectBounds *)e = *q;
    e->flags = fl;
    if (e->x0 < 0) e->x0 = 0;
    if (e->x1 > 0x100) e->x1 = 0x100;
    if (e->y0 < 0) e->y0 = 0;
    if (e->y1 > 0xc0) e->y1 = 0xc0;
    w->count++;
}

#pragma opt_strength_reduction off
s32 HitRects_FindAt(HitRectSet *hitRects, s32 x, s32 y, u32 m)
{
    s32 i;
    s32 ok;
    if (hitRects->enabled == 0) return -1;
    i = 0;
    goto cond;
body:
    {
        HitRect *e = &hitRects->rects[i];
        if ((e->flags & m) == 0) goto next;
        if (x < e->x0 || x > e->x1) ok = 0;
        else if (y < e->y0 || y > e->y1) ok = 0;
        else ok = 1;
        if (ok != 0) return i;
    }
next:
    i++;
cond:
    if (i < ((volatile HitRectSet *)hitRects)->count) goto body;
    return -1;
}

s32 HitRects_FindFilteredIndexAt(HitRectSet *hitRects, s32 x, s32 y, u32 filterMask)
{
    s32 i;
    s32 filteredIndex;
    s32 ok;
    if (hitRects->enabled == 0) return -1;
    filteredIndex = 0;
    i = 0;
    goto cond;
body:
    {
        HitRect *rect = &hitRects->rects[i];
        if ((rect->flags & filterMask) == 0) goto next;
        if (x < rect->x0 || x > rect->x1) ok = 0;
        else if (y < rect->y0 || y > rect->y1) ok = 0;
        else ok = 1;
        if (ok != 0) return filteredIndex;
        filteredIndex++;
    }
next:
    i++;
cond:
    if (i < ((volatile HitRectSet *)hitRects)->count) goto body;
    return -1;
}
#pragma opt_strength_reduction reset

u32 HitRects_HasOtherHitAt(HitRectSet *self, s32 x, s32 y)
{
    s32 hitRectIndex = 0;
    goto cond;
body:
    {
        HitRectSet *otherSet = gHitRectRegistry[hitRectIndex];
        if (otherSet != 0 && self != otherSet && otherSet->enabled != 0) {
            if (HitRects_FindAt(otherSet, x, y, 0x1f) != -1) return 1;
        }
    }
    hitRectIndex++;
cond:
    if (hitRectIndex < 8) goto body;
    return 0;
}

BOOL HitRects_IsRegistered(void *hitRects)
{
    s32 hitRectIndex;
    if (hitRects == 0) return 0;
    hitRectIndex = 0;
    goto cond;
body:
    if (hitRects == gHitRectRegistry[hitRectIndex]) return 1;
    hitRectIndex++;
cond:
    if (hitRectIndex < 8) goto body;
    return 0;
}

void HitRects_Register(void *p)
{
    s32 hitRectIndex;
    if (p == 0) return;
    hitRectIndex = 0;
    goto c1;
b1:
    if (p == gHitRectRegistry[hitRectIndex]) return;
    hitRectIndex++;
c1:
    if (hitRectIndex < 8) goto b1;
    hitRectIndex = 0;
    goto c2;
b2:
    if (gHitRectRegistry[hitRectIndex] == 0) {
        gHitRectRegistry[hitRectIndex] = p;
        return;
    }
    hitRectIndex++;
c2:
    if (hitRectIndex < 8) goto b2;
}

void HitRects_Unregister(void *p)
{
    s32 hitRectIndex = 0;
    s32 z1 = 0;
    s32 z2 = 0;
    goto cond;
body:
    if (p == 0) {
        gHitRectRegistry[hitRectIndex] = (void *)z2;
    } else if (p == gHitRectRegistry[hitRectIndex]) {
        gHitRectRegistry[hitRectIndex] = (void *)z1;
    }
    hitRectIndex++;
cond:
    if (hitRectIndex < 8) goto body;
}
