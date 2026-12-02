#include "types.h"

struct OsThread;

typedef struct {
    struct OsThread *head;
    struct OsThread *tail;
} OsThreadWaitQueue;

typedef char OsThreadWaitQueueSizeCheck[(sizeof(OsThreadWaitQueue) == 8) ? 1 : -1];

OsThreadWaitQueue gOsIrqWaitQueue;
