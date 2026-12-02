#include "types.h"
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
typedef struct N {
    u8 pad[0x21];
    u8 alphaControlBits;
    s16 displayEntryIndexOffset;
    u8 pad2[8];
    struct N *next;
} N;
extern u32 abs(u32 x);
extern void OS_SPrintf(char *buf, const char *fmt, u32 v);
extern s32 strlen(char *buf);
extern const char gGraphicsDisplayInstanceNumberFormatStorage[];
extern N *Graphics_FindDisplayInstanceNode(u32 displayInstance, u32 nodeId);
s32 Graphics_SetDisplayInstanceNumber(u32 displayInstance, u32 nodeId, u32 value, u32 paddingFlags)
{
    char digitText[0x20];
    s32 digitCount, i, shownNodeCount;
    N *node;
    OS_SPrintf(digitText, gGraphicsDisplayInstanceNumberFormatStorage, abs(value));
    digitCount = strlen(digitText);
    node = Graphics_FindDisplayInstanceNode(displayInstance, nodeId);
    shownNodeCount = 0;
    i = 0;
    goto cond;
body:
    node->alphaControlBits &= ~3;
    if (i < digitCount) {
        node->displayEntryIndexOffset = digitText[digitCount - i - 1] - 0x30;
        shownNodeCount++;
        node->alphaControlBits |= 1;
    } else {
        node->displayEntryIndexOffset = 0;
        if (paddingFlags & 2) {
            shownNodeCount++;
            node->alphaControlBits |= 3;
        } else if (paddingFlags & 1) {
            shownNodeCount++;
            node->alphaControlBits |= 1;
        }
    }
    node = node->next;
    i++;
cond:
    if (node != 0) goto body;
    return shownNodeCount;
}
