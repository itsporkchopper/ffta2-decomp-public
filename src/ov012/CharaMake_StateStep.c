#include "types.h"

extern u8 *data_ov012_021375c0;
extern void CharaMake_GetOrCreateState(void);
extern void CharaMake_DestroyWindows(u8 *);
extern s32 CharaMake_PollWindowDestruction(u8 *);
extern void CharaMake_ReleaseState(void);
extern s32 UiResource_AreLoadsComplete(void);
extern void CharaMake_CreateWindows(u8 *);
extern void CharaMake_RequestWindowDestruction(u8 *);
extern void CharaMake_ApplyChoiceResult(u8 *);
extern void CharaMake_ResetChoiceListPosition(u8 *);
extern void CharaMake_UpdateMessageText(u8 *);
extern s32 Pad_GetPressed(void);
extern u32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *, u8 *);

void CharaMake_StateStep(u32 *self) {
    u8 *state = data_ov012_021375c0;
    u8 b1, b0;
    s32 advanceInputBits;
    switch (self[2]) {
    case 3:
        CharaMake_GetOrCreateState();
        self[2] = 6;
        break;
    case 5:
        CharaMake_DestroyWindows(state);
        self[2] = 4;
        break;
    case 4:
        if (CharaMake_PollWindowDestruction(state) == 0) return;
        CharaMake_ReleaseState();
        self[2] = 1;
        break;
    case 6:
        if (UiResource_AreLoadsComplete() == 0) return;
        CharaMake_CreateWindows(state);
        *(s8 *)(state + 0x28) = 0;
        *(s8 *)(state + 0x2c) = 0;
        self[2] = 7;
        break;
    case 7:
        if (*(s8 *)(state + 0x2c) < 0x1f) *(s8 *)(state + 0x2c) = *(s8 *)(state + 0x2c) + 1;
        if (*(s8 *)(state + 0x2c) == 0x1f) self[2] = 0xa;
        break;
    case 8:
        if (*(s8 *)(state + 0x2c) > 0) *(s8 *)(state + 0x2c) = *(s8 *)(state + 0x2c) - 1;
        if (*(s8 *)(state + 0x2c) > 0) return;
        CharaMake_RequestWindowDestruction(state);
        self[2] = 9;
        break;
    case 9:
        if (CharaMake_PollWindowDestruction(state) == 0) return;
        CharaMake_ApplyChoiceResult(state);
        self[2] = 0xe;
        break;
    case 10:
        if (*(s8 *)(state + 0x28) < 0x1f) *(s8 *)(state + 0x28) = *(s8 *)(state + 0x28) + 2;
        if (*(s8 *)(state + 0x28) < 0x1f) return;
        *(s8 *)(state + 0x28) = 0x1f;
        *(u32 *)(state + 0x30) = 1;
        self[2] = 0xb;
        break;
    case 11:
        if (*(u32 *)(state + 0x30) != 0) return;
        *(s16 *)(state + 0x2a) = 0;
        self[2] = 0xc;
        break;
    case 12:
        if (*(s16 *)(state + 0x2a) < 0x20) *(s16 *)(state + 0x2a) = *(s16 *)(state + 0x2a) + 1;
        if (*(s16 *)(state + 0x2a) != 0x1f) return;
        *(s8 *)(state + 0x28) = 0x1f;
        self[2] = 0xd;
        break;
    case 13:
        if (*(s8 *)(state + 0x28) > 0) *(s8 *)(state + 0x28) = *(s8 *)(state + 0x28) - 1;
        if (*(s8 *)(state + 0x28) == 0) {
            CharaMake_ResetChoiceListPosition(state);
            state[0x26] = state[0x26] + 1;
            *(u32 *)(state + 0x34) = 0;
            *(s8 *)(state + 0x28) = 0;
            self[2] = 0xa;
        }
        if (state[0x26] >= state[0x25]) self[2] = 8;
        break;
    case 14:
        if (*(s8 *)(state + 0x2c) < 0x1f) *(s8 *)(state + 0x2c) = *(s8 *)(state + 0x2c) + 2;
        if (*(s8 *)(state + 0x2c) < 0x1f) return;
        *(s8 *)(state + 0x2c) = 0x1f;
        self[2] = 0x11;
        break;
    case 15:
        if (*(s8 *)(state + 0x2c) > 0) *(s8 *)(state + 0x2c) = *(s8 *)(state + 0x2c) - 2;
        if (*(s8 *)(state + 0x2c) > 0) return;
        *(s8 *)(state + 0x2c) = 0;
        CharaMake_RequestWindowDestruction(state);
        self[2] = 0x10;
        break;
    case 16:
        if (CharaMake_PollWindowDestruction(state) != 0) self[2] = 5;
        break;
    case 17:
        CharaMake_UpdateMessageText(state);
        *(s16 *)(state + 0x2a) = 0;
        self[2] = 0x12;
        break;
    case 18:
        if (*(s16 *)(state + 0x2a) < 0x20) *(s16 *)(state + 0x2a) = *(s16 *)(state + 0x2a) + 1;
        if (*(s16 *)(state + 0x2a) == 0x20) {
            advanceInputBits = Pad_GetPressed();
            if (Touch_GetFlags() & 2) {
                if (Touch_GetPos(&b1, &b0) != 0) advanceInputBits = 1;
            }
            if (advanceInputBits & 1) {
                state[0x27] = state[0x27] + 1;
                self[2] = 0x11;
            }
        }
        if (state[0x27] != 2) return;
        CharaMake_UpdateMessageText(state);
        self[2] = 0xf;
        break;
    }
}
