#include "types.h"
BOOL WorldMap_IsCursorCycleNodeKind(u32 x) {
    switch (x) {
    case 5: case 6: case 7: case 8: case 9: case 10: case 11:
    case 14: case 17: case 18: case 19: case 20:
        return 1;
    }
    return 0;
}
