#include "types.h"
extern u8 data_021298d3, data_021298d5, data_021298d2, data_021298d4;
BOOL MapCursor_HasPositionSnapshotChanged(void) {
    if (data_021298d3 != data_021298d5 || data_021298d2 != data_021298d4) return 1;
    return 0;
}
