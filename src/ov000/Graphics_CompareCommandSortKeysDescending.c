#include "types.h"

s32 Graphics_CompareCommandSortKeysDescending(s32 *firstCommand, s32 *secondCommand) {
    return secondCommand[2] - firstCommand[2];
}
