#include "assert_size.h"
#include "types.h"

typedef struct {
    u32 words[3];
} MapCellRecord;
SYSTEM_DATA_ASSERT_SIZE(MapCellRecord, 0xc);

typedef struct {
    u8 pad[8];
    u8 width, height;
    u16 pad0a;
    MapCellRecord cells[];
} MapCellTable;
SYSTEM_DATA_ASSERT_SIZE(MapCellTable, 0xc);

MapCellRecord *Map_GetCell(MapCellTable *table, u32 x, u32 y)
{
    if (x >= table->width) return 0;
    if (y >= table->height) return 0;
    return &table->cells[x + table->width * y];
}
