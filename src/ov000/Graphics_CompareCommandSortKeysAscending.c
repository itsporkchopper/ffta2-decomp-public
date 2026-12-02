#include "types.h"

s32 Graphics_CompareCommandSortKeysAscending(s32 *firstCommand, s32 *secondCommand) {
    return firstCommand[2] - secondCommand[2];
}
