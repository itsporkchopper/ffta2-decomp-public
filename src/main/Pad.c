#include "pad.h"

typedef struct {
    u16 heldKeys;
    u16 pressedKeys;
    u16 repeatKeys;
    u16 releasedKeys;
    u16 repeatTrackedKeys;
    s8 resetPollsRemaining;
    u8 repeatPhaseFlags;
    u8 repeatStartDelay;
    u8 repeatInterval;
    u16 repeatMask;
    s16 repeatCountdown;
    u32 disableFlags;
    u8 unclassifiedTail[4];
} PadState;

PadState gPad;

extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void Pad_Enable(s32 unused);

void Pad_Init(void)
{
    PadState *pad;
    MI_CpuFill8(&gPad, 0, 0x18);
    pad = &gPad;
    pad->repeatStartDelay = 0x10;
    pad->repeatInterval = 4;
    pad->repeatMask = 0xff0;
    pad->repeatTrackedKeys = 0x2fff;
    pad->disableFlags = 0;
    Pad_Enable(0);
}

void Pad_Update(void)
{
    PadState *pad = &gPad;
    u16 keys = ((*(vu16 *)0x04000130 | *(vu16 *)0x027fffa8) ^ 0x2fff) & 0x2fff;
    u16 prev;
    if (pad->resetPollsRemaining > 0 || (pad->disableFlags & 1)) {
        pad->heldKeys = 0;
        pad->repeatPhaseFlags &= ~3;
        pad->releasedKeys = 0;
        pad->repeatKeys = 0;
        pad->pressedKeys = 0;
        pad->repeatTrackedKeys = 0;
        pad->repeatCountdown = 0;
        if (pad->resetPollsRemaining > 0) pad->resetPollsRemaining--;
        return;
    }
    if ((keys & 0x30) == 0x30) {
        keys &= ~0x10;
    }
    if ((keys & 0xc0) == 0xc0) {
        keys &= ~0x80;
    }
    prev = pad->heldKeys;
    pad->pressedKeys = keys & (keys ^ prev);
    pad->repeatKeys = pad->pressedKeys;
    pad->releasedKeys = ~keys & prev;
    pad->heldKeys = keys;
    if (keys != 0 && pad->repeatTrackedKeys == keys) {
        if ((pad->repeatPhaseFlags & 3) == 0) {
            pad->repeatCountdown = pad->repeatStartDelay;
            pad->repeatPhaseFlags |= 1;
        } else if (pad->repeatPhaseFlags & 1) {
            if (pad->repeatCountdown > 0) pad->repeatCountdown--;
            if (pad->repeatCountdown == 0) {
                pad->repeatPhaseFlags &= ~1;
                pad->repeatPhaseFlags |= 2;
                pad->repeatCountdown = pad->repeatInterval;
                pad->repeatKeys |= keys & pad->repeatMask;
            }
        } else if (pad->repeatPhaseFlags & 2) {
            if (pad->repeatCountdown > 0) pad->repeatCountdown--;
            if (pad->repeatCountdown == 0) {
                pad->repeatKeys |= keys & pad->repeatMask;
                pad->repeatCountdown = pad->repeatInterval;
            }
        }
    } else {
        pad->repeatPhaseFlags &= ~3;
        pad->repeatCountdown = 0;
    }
    pad->repeatTrackedKeys = keys;
}

void Pad_Reset(void)
{
    PadState *pad = &gPad;
    pad->resetPollsRemaining = 1;
    pad->repeatTrackedKeys = pad->pressedKeys = pad->repeatKeys = pad->releasedKeys = pad->heldKeys = 0;
    pad->repeatPhaseFlags &= ~3;
    pad->repeatCountdown = 0;
}

void Pad_Enable(s32 unused)
{
    gPad.disableFlags = 0;
}

u16 Pad_GetHeld(void)
{
    return gPad.heldKeys;
}

u16 Pad_GetPressed(void)
{
    return gPad.pressedKeys;
}

u16 Pad_GetRepeat(void)
{
    return gPad.repeatKeys;
}

u16 Pad_GetReleased(void)
{
    return gPad.releasedKeys;
}

void Pad_ClearPressed(void)
{
    gPad.pressedKeys = 0;
}

void Pad_Disable(void)
{
    gPad.disableFlags = 1;
    Pad_Reset();
}
