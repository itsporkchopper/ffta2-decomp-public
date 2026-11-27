#include "types.h"

typedef struct { u8 pad0[0x2c]; u16 h2c; u16 h2e; u16 h30; } S;

s32 BattleVisual_UsesReactionAbilityPresentation(S *s)
{
    if (s->h2c & 1) {
        switch (s->h30) {
        case 0x336: case 0x337: case 0x338:
        case 0x341: case 0x343: case 0x344: case 0x346: case 0x348:
        case 0x34a: case 0x34b: case 0x34c:
            return 1;
        case 0x339: case 0x33a: case 0x33b: case 0x33c: case 0x33d: case 0x33e: case 0x33f: case 0x340:
        case 0x342: case 0x345: case 0x347: case 0x349:
            break;
        }
    }
    return 0;
}
