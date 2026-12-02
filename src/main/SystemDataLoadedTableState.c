#include "system_data.h"

typedef struct {
    u32 loadedTableAddress;
    u32 pendingFileRequestAddress;
} SystemDataTableSlot;

// linker-alias: gSystemDataPendingRequests gSystemDataTables 0x4 .bss
SystemDataTableSlot gSystemDataTables[SYSTEM_DATA_TABLE_COUNT];
